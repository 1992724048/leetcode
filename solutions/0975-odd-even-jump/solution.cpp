#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <map>
#include <memory>
#include <vector>

namespace {

constexpr unsigned kIndexBits = 15U;
constexpr unsigned kRangeBits = 17U;
constexpr unsigned kRadixBits = 9U;
constexpr unsigned kWordShift = 6U;
constexpr unsigned kWordBits = 1U << kWordShift;
constexpr unsigned kWordMask = kWordBits - 1U;
constexpr int kIndexLimit = static_cast<int>(1U << kIndexBits);
constexpr std::int64_t kRangeLimit = static_cast<std::int64_t>(1ULL << kRangeBits);
constexpr std::uint32_t kIndexMask = static_cast<std::uint32_t>(kIndexLimit - 1);
constexpr std::uint32_t kMissing = ~std::uint32_t{0};
constexpr int kRadixBuckets = static_cast<int>(1U << kRadixBits);
constexpr std::uint32_t kRadixMask = static_cast<std::uint32_t>(kRadixBuckets - 1);
constexpr int kHighBuckets = static_cast<int>(1U << (kRangeBits - kRadixBits));
constexpr std::size_t kBufferSlots = 5U;
constexpr unsigned kEvenFlag = 1U;
constexpr unsigned kOddFlag = 2U;

struct ValueBounds {
    int min_value;
    int max_value;
};

struct ScanBuffers {
    std::uint32_t* order;
    std::uint32_t* descending_order;
    std::uint32_t* next_odd;
    std::uint32_t* rank_of_index;
    std::uint32_t* scratch;
};

struct RankSuccessor {
    std::uint64_t* words;
    std::uint64_t* upper_words;
    std::uint32_t count;
    std::uint32_t upper_count;

    auto reset() const -> void {
        const auto word_count = static_cast<std::ptrdiff_t>((count + kWordMask) >> kWordShift);
        std::fill(words, words + word_count, 0ULL);
        std::fill(upper_words, upper_words + upper_count, 0ULL);
    }

    [[nodiscard]] auto find_next(std::uint32_t target) const -> std::uint32_t {
        if (target >= count) {
            return kMissing;
        }
        std::uint32_t word = target >> kWordShift;
        std::uint64_t bits = words[word] & (~0ULL << (target & kWordMask));
        if (bits == 0ULL) {
            const std::uint32_t upper_word = word >> kWordShift;
            const std::uint32_t upper_bit = (word & kWordMask) + 1U;
            const std::uint64_t upper =
                upper_bit < kWordBits ? (upper_words[upper_word] & (~0ULL << upper_bit)) : 0ULL;
            std::uint32_t found_word = kMissing;
            if (upper != 0ULL) {
                found_word = (upper_word << kWordShift) + static_cast<std::uint32_t>(std::countr_zero(upper));
            } else {
                for (std::uint32_t scan = upper_word + 1U; scan < upper_count; ++scan) {
                    if (upper_words[scan] != 0ULL) {
                        found_word = (scan << kWordShift) +
                                     static_cast<std::uint32_t>(std::countr_zero(upper_words[scan]));
                        break;
                    }
                }
            }
            if (found_word == kMissing) {
                return kMissing;
            }
            word = found_word;
            bits = words[word];
        }
        return (word << kWordShift) + static_cast<std::uint32_t>(std::countr_zero(bits));
    }

    auto insert(std::uint32_t rank) const -> void {
        const std::uint32_t word = rank >> kWordShift;
        if (words[word] == 0ULL) {
            upper_words[word >> kWordShift] |= 1ULL << (word & kWordMask);
        }
        words[word] |= 1ULL << (rank & kWordMask);
    }
};

template <typename Element>
auto allocate_uninitialized(std::size_t count) {
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): array-form allocation skips zero-initialization of scratch buffers
    return std::make_unique_for_overwrite<Element[]>(count);
}

auto solve_with_ordered_map(const std::vector<int>& arr) -> int {
    const std::size_t count = arr.size();
    std::vector<std::uint8_t> odd_ok(count, 0);
    std::vector<std::uint8_t> even_ok(count, 0);
    odd_ok[count - 1] = 1;
    even_ok[count - 1] = 1;
    std::map<int, int> nearest;
    nearest[arr[count - 1]] = static_cast<int>(count - 1);
    int good = 1;
    for (std::size_t offset = count - 1; offset > 0; --offset) {
        const std::size_t index = offset - 1;
        const int value = arr[index];
        const auto higher = nearest.lower_bound(value);
        if (higher != nearest.end()) {
            odd_ok[index] = even_ok[static_cast<std::size_t>(higher->second)];
            good += odd_ok[index];
        }
        const auto above = nearest.upper_bound(value);
        if (above != nearest.begin()) {
            const auto chosen = std::prev(above);
            even_ok[index] = odd_ok[static_cast<std::size_t>(chosen->second)];
        }
        nearest[value] = static_cast<int>(index);
    }
    return good;
}

template <typename Position>
auto fill_prefix_positions(Position* positions, int range) -> void {
    Position total = 0;
    for (int offset = 0; offset < range; ++offset) {
        const Position frequency = positions[offset];
        positions[offset] = total;
        total += frequency;
    }
}

auto pack_key(unsigned offset, unsigned index) -> std::uint32_t {
    return (offset << kIndexBits) | index;
}

auto sort_keys_by_value(const std::vector<int>& arr, ValueBounds bounds, const ScanBuffers& buffers) -> void {
    const int count = static_cast<int>(arr.size());
    const int range = bounds.max_value - bounds.min_value + 1;

    if (range <= count) {
        std::fill(buffers.scratch, buffers.scratch + range, std::uint32_t{0});
        for (const int value : arr) {
            ++buffers.scratch[value - bounds.min_value];
        }
        fill_prefix_positions(buffers.scratch, range);
        for (int index = 0; index < count; ++index) {
            const auto offset = static_cast<unsigned>(arr[static_cast<std::size_t>(index)] - bounds.min_value);
            const std::uint32_t position = buffers.scratch[offset]++;
            buffers.order[position] = pack_key(offset, static_cast<unsigned>(index));
            buffers.rank_of_index[index] = position;
        }
        return;
    }

    std::array<int, kRadixBuckets> low_storage{};
    int* low_counts = low_storage.data();
    for (const int value : arr) {
        const auto offset = static_cast<unsigned>(value - bounds.min_value);
        ++low_counts[offset & kRadixMask];
    }
    fill_prefix_positions(low_counts, kRadixBuckets);
    for (int index = 0; index < count; ++index) {
        const auto offset = static_cast<unsigned>(arr[static_cast<std::size_t>(index)] - bounds.min_value);
        buffers.scratch[low_counts[offset & kRadixMask]++] = pack_key(offset, static_cast<unsigned>(index));
    }

    std::array<int, kHighBuckets> high_storage{};
    int* high_counts = high_storage.data();
    for (int position = 0; position < count; ++position) {
        ++high_counts[buffers.scratch[position] >> (kIndexBits + kRadixBits)];
    }
    fill_prefix_positions(high_counts, kHighBuckets);
    for (int position = 0; position < count; ++position) {
        const std::uint32_t key = buffers.scratch[position];
        const auto destination = static_cast<std::uint32_t>(high_counts[key >> (kIndexBits + kRadixBits)]++);
        buffers.order[destination] = key;
        buffers.rank_of_index[key & kIndexMask] = destination;
    }
}

auto build_descending_order(const ScanBuffers& buffers, int count) -> void {
    const std::uint32_t* ascending_order = buffers.order;
    int rank_counter = 0;
    int group_end = count;
    while (group_end > 0) {
        const std::uint32_t value = ascending_order[group_end - 1] >> kIndexBits;
        int group_begin = group_end - 1;
        while (group_begin > 0 && (ascending_order[group_begin - 1] >> kIndexBits) == value) {
            --group_begin;
        }
        for (int position = group_begin; position < group_end; ++position) {
            const std::uint32_t key = ascending_order[position];
            buffers.descending_order[rank_counter] = key;
            buffers.rank_of_index[key & kIndexMask] = static_cast<std::uint32_t>(rank_counter);
            ++rank_counter;
        }
        group_end = group_begin;
    }
}

auto compute_odd_next(const ScanBuffers& buffers, const RankSuccessor& successor, std::uint32_t count) -> void {
    successor.reset();
    for (int index = static_cast<int>(count) - 1; index >= 0; --index) {
        const auto position = static_cast<std::size_t>(index);
        const std::uint32_t rank = successor.find_next(buffers.rank_of_index[position] + 1U);
        buffers.next_odd[position] = rank == kMissing ? kMissing : (buffers.order[rank] & kIndexMask);
        successor.insert(buffers.rank_of_index[position]);
    }
}

auto compute_even_next(const ScanBuffers& buffers, const RankSuccessor& successor, std::uint32_t count) -> void {
    successor.reset();
    const auto last = static_cast<std::size_t>(count - 1U);
    successor.insert(buffers.rank_of_index[last]);
    buffers.scratch[last] = kMissing;
    for (int index = static_cast<int>(count) - 2; index >= 0; --index) {
        const auto position = static_cast<std::size_t>(index);
        const std::uint32_t rank = successor.find_next(buffers.rank_of_index[position] + 1U);
        buffers.scratch[position] = rank == kMissing ? kMissing : (buffers.descending_order[rank] & kIndexMask);
        successor.insert(buffers.rank_of_index[position]);
    }
}

}  // namespace

class Solution {
public:
    auto oddEvenJumps(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int count = static_cast<int>(arr.size());
        if (count <= 1) {
            return count;
        }

        const auto bounds = std::ranges::minmax_element(arr);
        const ValueBounds values{.min_value = *bounds.min, .max_value = *bounds.max};
        const std::int64_t range64 = static_cast<std::int64_t>(values.max_value) - values.min_value + 1;
        if (count > kIndexLimit || range64 > kRangeLimit) {
            return solve_with_ordered_map(arr);
        }

        const auto buffer = allocate_uninitialized<std::uint32_t>(kBufferSlots * static_cast<std::size_t>(count));
        std::uint32_t* base = buffer.get();
        const auto slots = static_cast<std::ptrdiff_t>(count);
        const ScanBuffers buffers{
            .order = base,
            .descending_order = base + slots,
            .next_odd = base + (2 * slots),
            .rank_of_index = base + (3 * slots),
            .scratch = base + (4 * slots),
        };
        sort_keys_by_value(arr, values, buffers);

        const auto count_u = static_cast<std::uint32_t>(count);
        const auto word_count = (count_u + kWordMask) >> kWordShift;
        const auto upper_count = (word_count + kWordMask) >> kWordShift;
        const auto bitset = allocate_uninitialized<std::uint64_t>(
            static_cast<std::size_t>(word_count) + static_cast<std::size_t>(upper_count));
        std::uint64_t* words = bitset.get();
        const RankSuccessor successor{
            .words = words,
            .upper_words = words + word_count,
            .count = count_u,
            .upper_count = upper_count,
        };

        compute_odd_next(buffers, successor, count_u);
        build_descending_order(buffers, count);
        compute_even_next(buffers, successor, count_u);

        const auto flags = allocate_uninitialized<std::uint8_t>(static_cast<std::size_t>(count) + 1);
        std::uint8_t* flag_data = flags.get();
        flag_data[count] = 0;
        flag_data[count - 1] = static_cast<std::uint8_t>(kEvenFlag | kOddFlag);
        int good = 1;
        for (int index = count - 2; index >= 0; --index) {
            const std::uint32_t odd_target = buffers.next_odd[index];
            const std::uint32_t even_target = buffers.scratch[index];
            const auto odd_index = static_cast<std::size_t>(odd_target < count_u ? odd_target : count_u);
            const auto even_index = static_cast<std::size_t>(even_target < count_u ? even_target : count_u);
            const auto odd_reachable = static_cast<unsigned>(flag_data[odd_index]) & kEvenFlag;
            const auto even_reachable = (static_cast<unsigned>(flag_data[even_index]) & kOddFlag) >> 1U;
            flag_data[index] = static_cast<std::uint8_t>((odd_reachable << 1U) | even_reachable);
            good += static_cast<int>(odd_reachable);
        }
        return good;
    }
};
