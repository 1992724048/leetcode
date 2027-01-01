#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

namespace {

template <typename T>
using Buffer = std::unique_ptr<T[]>;  // NOLINT(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): owns a dynamically sized array

template <typename T>
[[nodiscard]] auto make_buffer(const std::size_t size) -> Buffer<T> {
    return std::make_unique_for_overwrite<T[]>(size);  // NOLINT(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): skips redundant value-initialization
}

}  // namespace

class MajorityChecker {
public:
    explicit MajorityChecker(std::vector<int>& arr) {
        const std::size_t count = arr.size();
        ids_ = make_buffer<std::uint16_t>(count);
        frequent_ids_.clear();

        int max_value = 0;
        for (const int value : arr) {
            max_value = std::max(max_value, value);
        }

        if (max_value <= (kDirectLimitFactor * static_cast<int>(count)) + kDirectLimitSlack) {
            build_direct(arr, max_value);
        } else {
            build_compressed(arr);
        }

        build_frequency_index(static_cast<int>(count), direct_ ? max_value + 1 : static_cast<int>(values_.size()));
        build_block_summaries(static_cast<int>(count));
    }

    auto query(int left, int right, int threshold) -> int {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (left, right, threshold) parameter order
        const int candidate = query_candidate(left, right);
        if (candidate < 0) {
            return -1;
        }

        const std::size_t base = static_cast<std::size_t>(candidate) + offset_bias_;
        const int total = static_cast<int>(offsets_[base + 1]) - static_cast<int>(offsets_[base]);
        if (total < threshold) {
            return -1;
        }

        if (has_rank_index_) {
            const int slot = rank_slot_[static_cast<std::size_t>(candidate)];
            if (slot >= 0) {
                const bool majority = rank_before(slot, right + 1) - rank_before(slot, left) >= threshold;
                return majority ? answer_value(candidate) : -1;
            }
        }

        const std::uint16_t* const begin = positions_.get() + offsets_[base];
        const int first = lower_bound_index(begin, total, left);
        const int last = first + lower_bound_index(begin + first, total - first, right + 1);
        return last - first >= threshold ? answer_value(candidate) : -1;
    }

private:
    struct Candidate {
        std::int16_t value;
        std::int16_t count;
    };

    static constexpr unsigned kBlockShift = 4U;
    static constexpr int kBlockSize = static_cast<int>(1U << kBlockShift);
    static constexpr unsigned kWordShift = 6U;
    static constexpr unsigned kWordMask = (1U << kWordShift) - 1U;
    static constexpr unsigned kIndexShift = 32U;
    static constexpr int kDirectLimitFactor = 8;
    static constexpr int kDirectLimitSlack = 256;
    static constexpr int kFrequentThreshold = 256;

    void build_direct(const std::vector<int>& arr, int max_value) {
        direct_ = true;
        offset_bias_ = 1;

        const std::size_t max_key = static_cast<std::size_t>(max_value) + 1;
        offsets_.assign(max_key + 2, 0);
        for (const int value : arr) {
            const std::size_t slot = static_cast<std::size_t>(value) + 1;
            ++offsets_[slot];
            if (offsets_[slot] == static_cast<std::uint16_t>(kFrequentThreshold)) {
                frequent_ids_.push_back(value);
            }
        }
        for (std::size_t key = 1; key <= max_key; ++key) {
            offsets_[key] = static_cast<std::uint16_t>(offsets_[key] + offsets_[key - 1]);
        }
        offsets_[max_key + 1] = static_cast<std::uint16_t>(arr.size());

        positions_ = make_buffer<std::uint16_t>(arr.size());
        for (std::size_t index = arr.size(); index-- > 0;) {
            const int value = arr[index];
            ids_[index] = static_cast<std::uint16_t>(value);
            std::uint16_t& write_slot = offsets_[static_cast<std::size_t>(value) + 1];
            --write_slot;
            positions_[write_slot] = static_cast<std::uint16_t>(index);
        }
    }

    void build_compressed(const std::vector<int>& arr) {
        direct_ = false;
        offset_bias_ = 0;

        const std::size_t count = arr.size();
        std::vector<std::uint64_t> keys(count);
        for (std::size_t index = 0; index < count; ++index) {
            keys[index] = (static_cast<std::uint64_t>(static_cast<std::uint32_t>(arr[index])) << kIndexShift) |
                          static_cast<std::uint32_t>(index);
        }
        std::ranges::sort(keys);

        positions_ = make_buffer<std::uint16_t>(count);
        values_.clear();
        values_.reserve(count);
        offsets_.clear();
        offsets_.reserve(count + 1);
        offsets_.push_back(0);

        int current_id = -1;
        int previous_value = 0;
        bool has_previous = false;
        for (std::size_t rank = 0; rank < count; ++rank) {
            const std::uint64_t key = keys[rank];
            const int value = static_cast<int>(static_cast<std::uint32_t>(key >> kIndexShift));
            const int index = static_cast<int>(static_cast<std::uint32_t>(key));
            if (!has_previous || value != previous_value) {
                if (has_previous) {
                    offsets_.push_back(static_cast<std::uint16_t>(rank));
                }
                values_.push_back(value);
                ++current_id;
                previous_value = value;
                has_previous = true;
            }
            positions_[rank] = static_cast<std::uint16_t>(index);
            ids_[static_cast<std::size_t>(index)] = static_cast<std::uint16_t>(current_id);
        }
        offsets_.push_back(static_cast<std::uint16_t>(count));
    }

    void build_frequency_index(int count, int id_space) {  // NOLINT(bugprone-easily-swappable-parameters): callers pass (element count, id domain size) in a fixed order
        has_rank_index_ = false;
        if (count < kFrequentThreshold) {
            return;
        }

        if (!direct_) {
            for (int value_id = 0; value_id < id_space; ++value_id) {
                const auto base = static_cast<std::size_t>(value_id);
                if (offsets_[base + 1] - offsets_[base] >= kFrequentThreshold) {
                    frequent_ids_.push_back(value_id);
                }
            }
        }
        if (frequent_ids_.empty()) {
            return;
        }

        rank_words_ = static_cast<int>((static_cast<unsigned>(count) + kWordMask) >> kWordShift);
        const int slot_count = static_cast<int>(frequent_ids_.size());
        const std::size_t bits_count = static_cast<std::size_t>(slot_count) * static_cast<std::size_t>(rank_words_);
        rank_bits_ = make_buffer<std::uint64_t>(bits_count);
        std::fill_n(rank_bits_.get(), bits_count, std::uint64_t{0});
        rank_prefix_ = make_buffer<std::uint16_t>(
            static_cast<std::size_t>(slot_count) * static_cast<std::size_t>(rank_words_ + 1));
        rank_slot_ = make_buffer<std::int16_t>(static_cast<std::size_t>(id_space));
        std::fill_n(rank_slot_.get(), static_cast<std::size_t>(id_space), static_cast<std::int16_t>(-1));

        const std::uint16_t* const positions = positions_.get();
        for (int slot = 0; slot < slot_count; ++slot) {
            const auto slot_size = static_cast<std::size_t>(slot);
            const int value_id = frequent_ids_[slot_size];
            rank_slot_[static_cast<std::size_t>(value_id)] = static_cast<std::int16_t>(slot);

            const std::size_t base = static_cast<std::size_t>(value_id) + offset_bias_;
            const int start = offsets_[base];
            const int end = offsets_[base + 1];
            std::uint64_t* const bits =
                rank_bits_.get() + (slot_size * static_cast<std::size_t>(rank_words_));
            for (int index = start; index < end; ++index) {
                const auto bit_position = static_cast<unsigned>(positions[index]);
                bits[bit_position >> kWordShift] |= std::uint64_t{1} << (bit_position & kWordMask);
            }

            std::uint16_t* const prefix =
                rank_prefix_.get() + (slot_size * static_cast<std::size_t>(rank_words_ + 1));
            std::uint32_t running = 0;
            prefix[0] = 0;
            for (int word = 0; word < rank_words_; ++word) {
                running += static_cast<std::uint32_t>(std::popcount(bits[static_cast<std::size_t>(word)]));
                prefix[word + 1] = static_cast<std::uint16_t>(running);
            }
        }
        has_rank_index_ = true;
    }

    [[nodiscard]] auto rank_before(int slot, int position) const -> int {  // NOLINT(bugprone-easily-swappable-parameters): callers pass (rank slot, array position) in a fixed order
        const auto position_bits = static_cast<unsigned>(position);
        const int word = static_cast<int>(position_bits >> kWordShift);
        const unsigned bit = position_bits & kWordMask;
        const std::size_t prefix_width = static_cast<std::size_t>(rank_words_) + 1;
        const std::uint16_t* const prefix =
            rank_prefix_.get() + (static_cast<std::size_t>(slot) * prefix_width);
        int rank = prefix[word];
        if (bit != 0U) {
            const std::size_t bit_base = static_cast<std::size_t>(slot) * static_cast<std::size_t>(rank_words_);
            const std::uint64_t word_bits = rank_bits_[bit_base + static_cast<std::size_t>(word)];
            const std::uint64_t mask = (std::uint64_t{1} << bit) - 1;
            rank += std::popcount(word_bits & mask);
        }
        return rank;
    }

    [[nodiscard]] auto answer_value(int candidate) const -> int {
        return direct_ ? candidate : values_[static_cast<std::size_t>(candidate)];
    }

    void build_block_summaries(int count) {
        block_count_ = (count + kBlockSize - 1) / kBlockSize;
        prefix_summary_ = make_buffer<Candidate>(static_cast<std::size_t>(count));
        suffix_summary_ = make_buffer<Candidate>(static_cast<std::size_t>(count));
        block_summary_ = make_buffer<Candidate>(static_cast<std::size_t>(block_count_));

        const std::uint16_t* const ids = ids_.get();
        for (int block = 0; block < block_count_; ++block) {
            const int start = block * kBlockSize;
            const int end = std::min(start + kBlockSize, count);
            const auto start_offset = static_cast<std::size_t>(start);

            Candidate acc{.value = -1, .count = 0};
            for (int offset = 0; offset < end - start; ++offset) {
                acc = absorb_element(acc, ids[start + offset]);
                prefix_summary_[start_offset + static_cast<std::size_t>(offset)] = acc;
            }
            block_summary_[static_cast<std::size_t>(block)] = acc;

            acc = Candidate{.value = -1, .count = 0};
            for (int offset = end - start - 1; offset >= 0; --offset) {
                acc = absorb_element(acc, ids[start + offset]);
                suffix_summary_[start_offset + static_cast<std::size_t>(offset)] = acc;
            }
        }

        build_sparse_table();
    }

    void build_sparse_table() {
        sparse_level_count_ = block_count_ > 1 ? std::bit_width(static_cast<unsigned>(block_count_ - 1)) : 0;
        const std::size_t table_size =
            static_cast<std::size_t>(sparse_level_count_) * static_cast<std::size_t>(block_count_);
        sparse_table_ = make_buffer<Candidate>(table_size);

        for (int level = 0; level < sparse_level_count_; ++level) {
            const int half = static_cast<int>(1U << static_cast<unsigned>(level));
            const int span = half * 2;
            const std::size_t level_base = static_cast<std::size_t>(level) * static_cast<std::size_t>(block_count_);

            for (int group = 0; group < block_count_; group += span) {
                const int middle = group + half;
                const int left_end = std::min(middle, block_count_);

                Candidate acc{.value = -1, .count = 0};
                for (int block = left_end - 1; block >= group; --block) {
                    acc = merge_candidates(block_summary_[static_cast<std::size_t>(block)], acc);
                    sparse_table_[level_base + static_cast<std::size_t>(block)] = acc;
                }

                if (middle < block_count_) {
                    acc = Candidate{.value = -1, .count = 0};
                    const int right_end = std::min(group + span, block_count_);
                    for (int block = middle; block < right_end; ++block) {
                        acc = merge_candidates(acc, block_summary_[static_cast<std::size_t>(block)]);
                        sparse_table_[level_base + static_cast<std::size_t>(block)] = acc;
                    }
                }
            }
        }
    }

    [[nodiscard]] auto block_range_summary(int left_block, int right_block) const -> Candidate {
        if (left_block == right_block) {
            return block_summary_[static_cast<std::size_t>(left_block)];
        }

        const auto block_xor = static_cast<unsigned>(left_block) ^ static_cast<unsigned>(right_block);
        const int level = std::bit_width(block_xor) - 1;
        const std::size_t base = static_cast<std::size_t>(level) * static_cast<std::size_t>(block_count_);
        return merge_candidates(sparse_table_[base + static_cast<std::size_t>(left_block)],
                                sparse_table_[base + static_cast<std::size_t>(right_block)]);
    }

    [[nodiscard]] static auto lower_bound_index(const std::uint16_t* data, int size, int target) -> int {  // NOLINT(bugprone-easily-swappable-parameters): callers pass (data, size, target) in a fixed order
        if (size == 0) {
            return 0;
        }

        const std::uint16_t* base = data;
        auto length = static_cast<unsigned>(size);
        while (length > 1U) {
            const int half = static_cast<int>(length >> 1U);
            const bool in_right = std::cmp_less(base[half], target);
            base += in_right ? half : 0;
            length -= static_cast<unsigned>(half);
        }

        return static_cast<int>(base - data) + (std::cmp_less(*base, target) ? 1 : 0);
    }

    [[nodiscard]] static auto absorb_element(Candidate candidate, int value_id) -> Candidate {
        if (candidate.count == 0) {
            return Candidate{.value = static_cast<std::int16_t>(value_id), .count = 1};
        }
        if (candidate.value == value_id) {
            return Candidate{
                .value = static_cast<std::int16_t>(value_id),
                .count = static_cast<std::int16_t>(candidate.count + 1),
            };
        }

        return Candidate{.value = candidate.value, .count = static_cast<std::int16_t>(candidate.count - 1)};
    }

    [[nodiscard]] static auto merge_candidates(Candidate first, Candidate second) -> Candidate {
        const int first_value = first.value;
        const int second_value = second.value;
        const int difference = static_cast<int>(first.count) - static_cast<int>(second.count);
        const bool same_value = first_value == second_value;
        const int magnitude = difference >= 0 ? difference : -difference;
        const int leading_value = difference >= 0 ? first_value : second_value;
        return Candidate{
            .value = static_cast<std::int16_t>(same_value ? first_value : leading_value),
            .count = static_cast<std::int16_t>(same_value ? static_cast<int>(first.count) + second.count : magnitude),
        };
    }

    [[nodiscard]] auto query_candidate(int left, int right) const -> int {  // NOLINT(bugprone-easily-swappable-parameters): callers pass the subarray bounds in (left, right) order
        const int left_block = static_cast<int>(static_cast<unsigned>(left) >> kBlockShift);
        const int right_block = static_cast<int>(static_cast<unsigned>(right) >> kBlockShift);
        if (left_block == right_block) {
            const std::uint16_t* const ids = ids_.get();
            Candidate acc{.value = -1, .count = 0};
            for (int index = left; index <= right; ++index) {
                acc = absorb_element(acc, ids[index]);
            }
            return acc.count > 0 ? static_cast<int>(acc.value) : -1;
        }

        Candidate acc = suffix_summary_[static_cast<std::size_t>(left)];
        const int inner_left = left_block + 1;
        const int inner_right = right_block - 1;
        if (inner_left <= inner_right) {
            acc = merge_candidates(acc, block_range_summary(inner_left, inner_right));
        }
        acc = merge_candidates(acc, prefix_summary_[static_cast<std::size_t>(right)]);
        return acc.count > 0 ? static_cast<int>(acc.value) : -1;
    }

    Buffer<std::uint16_t> positions_;
    Buffer<std::uint16_t> ids_;
    Buffer<Candidate> prefix_summary_;
    Buffer<Candidate> suffix_summary_;
    Buffer<Candidate> block_summary_;
    Buffer<Candidate> sparse_table_;
    Buffer<std::uint64_t> rank_bits_;
    Buffer<std::uint16_t> rank_prefix_;
    Buffer<std::int16_t> rank_slot_;
    std::vector<std::uint16_t> offsets_;
    std::vector<int> values_;
    std::vector<int> frequent_ids_;
    std::size_t offset_bias_ = 0;
    int block_count_ = 0;
    int sparse_level_count_ = 0;
    int rank_words_ = 0;
    bool direct_ = false;
    bool has_rank_index_ = false;
};
