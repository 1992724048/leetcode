#include <algorithm>
#include <bit>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

constexpr std::uint64_t kHashBase = 0x9E3779B97F4A7C15ULL;
constexpr std::uint64_t kHashMultiplier = 0x517CC1B727220A95ULL;
constexpr std::uint64_t kPairLowMask = 0xFFFFFFFFULL;
constexpr std::uint64_t kByteSwapMask = 0x00FF00FF00FF00FFULL;
constexpr std::uint64_t kHalfWordSwapMask = 0x0000FFFF0000FFFFULL;
constexpr std::size_t kMinHashCapacity = 16;
constexpr std::size_t kCharacterCount = 256;
constexpr unsigned kByteBitCount = 8U;
constexpr unsigned kHalfWordBitCount = 16U;
constexpr unsigned kWordBitCount = 32U;
constexpr int kInverseIterations = 6;

constexpr auto modular_inverse_odd(const std::uint64_t value) -> std::uint64_t {
    std::uint64_t inverse = 1;
    for (int step = 0; step < kInverseIterations; ++step) {
        inverse *= 2 - (value * inverse);
    }
    return inverse;
}

constexpr std::uint64_t kInverseHashBase = modular_inverse_odd(kHashBase);
static_assert(kHashBase * kInverseHashBase == 1ULL, "hash base must be invertible modulo 2^64");

struct HashSlot {
    std::uint32_t fingerprint;
    int head;
};

class ReversedHashIndex {
public:
    explicit ReversedHashIndex(const std::size_t count) {
        std::size_t capacity = kMinHashCapacity;
        while (capacity < (count * 2) + 1) {
            capacity *= 2;
        }

        slots_.assign(capacity, HashSlot{.fingerprint = 0, .head = -1});
        next_.assign(count, -1);
        mask_ = capacity - 1;
        slot_shift_ = static_cast<unsigned>(std::numeric_limits<std::uint64_t>::digits - std::countr_zero(capacity));
    }

    void note_boundaries(const std::string& word) {
        if (!word.empty()) {
            set_char_bit(word_last_chars_, word.back());
            set_char_bit(word_first_chars_, word.front());
        }
    }

    void insert(const std::uint64_t hash, const int index) {  // NOLINT(bugprone-easily-swappable-parameters): hash and index are distinct word key/value roles fixed by the caller
        const std::uint64_t mixed = hash * kHashMultiplier;
        const auto fingerprint = static_cast<std::uint32_t>(mixed);
        auto slot = static_cast<std::size_t>(mixed >> slot_shift_);
        while (slots_[slot].head >= 0 && slots_[slot].fingerprint != fingerprint) {
            slot = (slot + 1) & mask_;
        }

        if (slots_[slot].head < 0) {
            slots_[slot].fingerprint = fingerprint;
        }

        next_[static_cast<std::size_t>(index)] = slots_[slot].head;
        slots_[slot].head = index;
    }

    [[nodiscard]] auto find_head(const std::uint64_t hash) const -> int {
        const std::uint64_t mixed = hash * kHashMultiplier;
        const auto fingerprint = static_cast<std::uint32_t>(mixed);
        auto slot = static_cast<std::size_t>(mixed >> slot_shift_);
        while (slots_[slot].head >= 0) {
            if (slots_[slot].fingerprint == fingerprint) {
                return slots_[slot].head;
            }
            slot = (slot + 1) & mask_;
        }
        return -1;
    }

    [[nodiscard]] auto next(const int index) const -> int {
        return next_[static_cast<std::size_t>(index)];
    }

    [[nodiscard]] auto accepts_piece_front(const char value) const -> bool {
        return has_char_bit(word_last_chars_, value);
    }

    [[nodiscard]] auto accepts_piece_back(const char value) const -> bool {
        return has_char_bit(word_first_chars_, value);
    }

    [[nodiscard]] auto accepts_boundary(const std::string_view piece) const -> bool {
        if (piece.empty()) {
            return true;
        }

        return has_char_bit(word_last_chars_, piece.front()) && has_char_bit(word_first_chars_, piece.back());
    }

private:
    static void set_char_bit(std::bitset<kCharacterCount>& bits, const char value) {
        bits.set(static_cast<std::size_t>(static_cast<unsigned char>(value)));
    }

    [[nodiscard]] static auto has_char_bit(const std::bitset<kCharacterCount>& bits, const char value) -> bool {
        return bits.test(static_cast<std::size_t>(static_cast<unsigned char>(value)));
    }

    std::vector<HashSlot> slots_;
    std::vector<int> next_;
    std::bitset<kCharacterCount> word_last_chars_;
    std::bitset<kCharacterCount> word_first_chars_;
    std::size_t mask_ = 0;
    unsigned slot_shift_ = 0;
};

struct PalindromeRadii {
    std::vector<int> odd;
    std::vector<int> even;
};

auto as_index(const int value) -> std::size_t {
    return static_cast<std::size_t>(value);
}

void odd_palindrome_radii(const std::string& text, std::vector<int>& radii) {
    const int length = static_cast<int>(text.size());
    radii.resize(as_index(length));
    const char* const data = text.data();
    int* const result = radii.data();
    int left = 0;
    int right = -1;

    for (int center = 0; center < length; ++center) {
        int radius = 1;
        if (center <= right) {
            const int mirrored = left + right - center;
            radius = std::min(result[mirrored], right - center + 1);
        }

        while (center - radius >= 0 && center + radius < length
            && data[center - radius] == data[center + radius]) {
            ++radius;
        }

        result[center] = radius;
        if (center + radius - 1 > right) {
            left = center - radius + 1;
            right = center + radius - 1;
        }
    }
}

void even_palindrome_radii(const std::string& text, std::vector<int>& radii) {
    const int length = static_cast<int>(text.size());
    radii.resize(as_index(length));
    const char* const data = text.data();
    int* const result = radii.data();
    int left = 0;
    int right = -1;

    for (int center = 0; center < length; ++center) {
        int radius = 0;
        if (center <= right) {
            const int mirrored = left + right - center + 1;
            radius = std::min(result[mirrored], right - center + 1);
        }

        while (center - radius - 1 >= 0 && center + radius < length
            && data[center - radius - 1] == data[center + radius]) {
            ++radius;
        }

        result[center] = radius;
        if (center + radius - 1 > right) {
            left = center - radius;
            right = center + radius - 1;
        }
    }
}

auto is_prefix_palindrome(const int length, const PalindromeRadii& radii) -> bool {
    if (length <= 1) {
        return true;
    }

    const int center = length / 2;
    if (length % 2 == 1) {
        return radii.odd[as_index(center)] >= center + 1;
    }

    return radii.even[as_index(center)] >= center;
}

auto is_suffix_palindrome(const int start, const int total_length, const PalindromeRadii& radii) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): start and total_length are validated by the caller in fixed order
    const int length = total_length - start;
    if (length <= 1) {
        return true;
    }

    const int center = start + (length / 2);
    if (length % 2 == 1) {
        return radii.odd[as_index(center)] >= (length / 2) + 1;
    }

    return radii.even[as_index(center)] >= length / 2;
}

constexpr auto pack_pair(const int left, const int right) -> std::uint64_t {  // NOLINT(bugprone-easily-swappable-parameters): left and right order is the emitted pair direction fixed by the caller
    const auto left_code = static_cast<std::uint64_t>(static_cast<std::uint32_t>(left));
    const auto right_code = static_cast<std::uint64_t>(static_cast<std::uint32_t>(right));
    return (left_code << kWordBitCount) | right_code;
}

constexpr auto packed_left(const std::uint64_t packed) -> std::size_t {
    return static_cast<std::size_t>(packed >> kWordBitCount);
}

constexpr auto packed_right(const std::uint64_t packed) -> std::size_t {
    return static_cast<std::size_t>(packed & kPairLowMask);
}

void sort_packed_pairs(std::vector<std::uint64_t>& pairs, const std::size_t index_count) {
    constexpr std::size_t kCountingThreshold = 2048;
    if (pairs.size() < kCountingThreshold) {
        std::ranges::sort(pairs);
        return;
    }

    std::vector<std::uint64_t> scratch(pairs.size());
    std::vector<int> offsets(index_count, 0);
    for (const std::uint64_t packed : pairs) {
        ++offsets[packed_right(packed)];
    }

    int running = 0;
    for (int& offset : offsets) {
        const int count = offset;
        offset = running;
        running += count;
    }

    for (const std::uint64_t packed : pairs) {
        scratch[as_index(offsets[packed_right(packed)]++)] = packed;
    }

    std::ranges::fill(offsets, 0);
    for (const std::uint64_t packed : scratch) {
        ++offsets[packed_left(packed)];
    }

    running = 0;
    for (int& offset : offsets) {
        const int count = offset;
        offset = running;
        running += count;
    }

    for (const std::uint64_t packed : scratch) {
        pairs[as_index(offsets[packed_left(packed)]++)] = packed;
    }
}

constexpr auto reverse_bytes(std::uint64_t value) -> std::uint64_t {
    value = ((value & kByteSwapMask) << kByteBitCount) | ((value >> kByteBitCount) & kByteSwapMask);
    value = ((value & kHalfWordSwapMask) << kHalfWordBitCount) | ((value >> kHalfWordBitCount) & kHalfWordSwapMask);
    return std::rotl(value, static_cast<int>(kWordBitCount));
}

auto load_u64(const char* const source) -> std::uint64_t {
    std::uint64_t value = 0;
    std::memcpy(&value, source, sizeof(value));
    return value;
}

auto matches_reversed_word(const std::string_view piece, const std::string& word) -> bool {
    const std::size_t length = piece.size();
    if (length != word.size()) {
        return false;
    }

    constexpr std::size_t chunk_bytes = sizeof(std::uint64_t);
    const char* const front = piece.data();
    const char* const back = word.data();
    if constexpr (std::endian::native == std::endian::little) {
        std::size_t offset = 0;
        while (offset + chunk_bytes <= length) {
            if (load_u64(front + offset) != reverse_bytes(load_u64(back + (length - offset - chunk_bytes)))) {
                return false;
            }
            offset += chunk_bytes;
        }

        while (offset < length) {
            if (front[offset] != back[length - 1 - offset]) {
                return false;
            }
            ++offset;
        }
        return true;
    } else {
        for (std::size_t offset = 0; offset < length; ++offset) {
            if (front[offset] != back[length - 1 - offset]) {
                return false;
            }
        }
        return true;
    }
}

void append_matches(const std::vector<std::string>& words, const ReversedHashIndex& hash_index, const std::uint64_t hash, const std::string_view piece, const int current_index, const bool current_is_left, std::vector<std::uint64_t>& pairs) {
    for (int other = hash_index.find_head(hash); other >= 0; other = hash_index.next(other)) {
        if (other == current_index) {
            continue;
        }

        if (!matches_reversed_word(piece, words[as_index(other)])) {
            continue;
        }

        if (current_is_left) {
            pairs.push_back(pack_pair(current_index, other));
        } else {
            pairs.push_back(pack_pair(other, current_index));
        }
    }
}

class PalindromePairSolver {
public:
    explicit PalindromePairSolver(const std::vector<std::string>& words)
        : words_(&words), word_count_(words.size()), hash_index_(words.size()) {}

    auto solve() -> std::vector<std::vector<int>> {
        if (word_count_ == 0) {
            return {};
        }

        prepare_tables();
        if (!has_possible_query()) {
            return {};
        }

        build_index();
        scaled_.assign(max_length_ + 1, 0);
        found_pairs_.reserve(word_count_ * 2);
        for (std::size_t index = 0; index < word_count_; ++index) {
            query_word(index);
        }

        sort_packed_pairs(found_pairs_, word_count_);
        return materialize_result();
    }

private:
    void prepare_tables() {
        for (const std::string& word : *words_) {
            max_length_ = std::max(max_length_, word.size());
        }

        powers_.assign(max_length_ + 1, 1);
        inverse_powers_.assign(max_length_ + 1, 1);
        for (std::size_t length = 1; length <= max_length_; ++length) {
            powers_[length] = powers_[length - 1] * kHashBase;
            inverse_powers_[length] = inverse_powers_[length - 1] * kInverseHashBase;
        }

        std::vector<std::uint8_t> length_present(max_length_ + 1, 0);
        for (const std::string& word : *words_) {
            length_present[word.size()] = 1;
        }

        present_lengths_.reserve(max_length_ + 1);
        for (std::size_t length = 0; length <= max_length_; ++length) {
            if (length_present[length] != 0) {
                present_lengths_.push_back(static_cast<int>(length));
            }
        }
        min_present_length_ = present_lengths_.front();
    }

    [[nodiscard]] auto has_possible_query() -> bool {
        for (const std::string& word : *words_) {
            hash_index_.note_boundaries(word);
        }

        if (min_present_length_ == 0) {
            return true;
        }

        return std::ranges::any_of(*words_, [this](const std::string& word) -> bool {
            return hash_index_.accepts_piece_front(word.front()) || hash_index_.accepts_piece_back(word.back());
        });
    }

    void build_index() {
        for (std::size_t index = 0; index < word_count_; ++index) {
            const std::string& word = (*words_)[index];
            const char* const data = word.data();
            std::uint64_t reversed_hash = 0;
            for (std::size_t position = 0; position < word.size(); ++position) {
                reversed_hash += static_cast<std::uint64_t>(static_cast<unsigned char>(data[position])) * powers_[position];
            }
            hash_index_.insert(reversed_hash, static_cast<int>(index));
        }
    }

    void query_word(const std::size_t index) {
        current_word_ = &(*words_)[index];
        current_data_ = current_word_->data();
        current_length_ = static_cast<int>(current_word_->size());
        current_index_ = static_cast<int>(index);
        current_view_ = std::string_view(*current_word_);
        suffix_split_possible_ = min_present_length_ == 0 || hash_index_.accepts_piece_front(current_data_[0]);
        prefix_split_possible_ = min_present_length_ == 0 || hash_index_.accepts_piece_back(current_data_[current_length_ - 1]);
        if (!suffix_split_possible_ && !prefix_split_possible_) {
            return;
        }

        fill_scaled_hashes();
        if (needs_radii()) {
            odd_palindrome_radii(*current_word_, radii_.odd);
            even_palindrome_radii(*current_word_, radii_.even);
        }

        for (const int candidate_length : present_lengths_) {
            if (candidate_length > current_length_) {
                break;
            }

            query_suffix_split(candidate_length);
            query_prefix_split(candidate_length);
        }
    }

    // Forward hash of prefix k is scaled[k] * B^(k-1); inverse powers keep the accumulation a pure add chain.
    void fill_scaled_hashes() {
        std::uint64_t running = 0;
        scaled_[0] = 0;
        for (int position = 0; position < current_length_; ++position) {
            running += static_cast<std::uint64_t>(static_cast<unsigned char>(current_data_[position])) * inverse_powers_[as_index(position)];
            scaled_[as_index(position + 1)] = running;
        }
    }

    [[nodiscard]] auto suffix_branch_needs_radii(const int candidate_length) const -> bool {
        if (current_length_ - candidate_length < 2) {
            return false;
        }
        if (candidate_length == 0) {
            return true;
        }
        return suffix_split_possible_ && hash_index_.accepts_piece_back(current_data_[candidate_length - 1]);
    }

    [[nodiscard]] auto prefix_branch_needs_radii(const int candidate_length) const -> bool {
        if (candidate_length >= current_length_) {
            return false;
        }

        const int split = current_length_ - candidate_length;
        if (split < 2) {
            return false;
        }
        if (candidate_length == 0) {
            return true;
        }
        return hash_index_.accepts_piece_front(current_data_[split]) && prefix_split_possible_;
    }

    [[nodiscard]] auto needs_radii() const -> bool {
        if (current_length_ < min_present_length_ + 2) {
            return false;
        }

        for (const int candidate_length : present_lengths_) {
            if (candidate_length > current_length_) {
                break;
            }
            if (suffix_branch_needs_radii(candidate_length) || prefix_branch_needs_radii(candidate_length)) {
                return true;
            }
        }
        return false;
    }

    void query_suffix_split(const int candidate_length) {
        const std::string_view piece = current_view_.substr(0, as_index(candidate_length));
        if (!hash_index_.accepts_boundary(piece) || !is_suffix_palindrome(candidate_length, current_length_, radii_)) {
            return;
        }

        const std::uint64_t prefix_hash = (candidate_length == 0)
            ? 0
            : scaled_[as_index(candidate_length)] * powers_[as_index(candidate_length - 1)];
        append_matches(*words_, hash_index_, prefix_hash, piece, current_index_, true, found_pairs_);
    }

    void query_prefix_split(const int candidate_length) {
        if (candidate_length >= current_length_) {
            return;
        }

        const int split = current_length_ - candidate_length;
        const std::string_view piece = current_view_.substr(as_index(split));
        if (!hash_index_.accepts_boundary(piece) || !is_prefix_palindrome(split, radii_)) {
            return;
        }

        const std::uint64_t suffix_hash = powers_[as_index(current_length_ - 1)]
            * (scaled_[as_index(current_length_)] - scaled_[as_index(split)]);
        append_matches(*words_, hash_index_, suffix_hash, piece, current_index_, false, found_pairs_);
    }

    [[nodiscard]] auto materialize_result() const -> std::vector<std::vector<int>> {
        std::vector<std::vector<int>> pairs;
        pairs.reserve(found_pairs_.size());
        for (const std::uint64_t packed : found_pairs_) {
            pairs.push_back({static_cast<int>(packed >> kWordBitCount), static_cast<int>(packed & kPairLowMask)});
        }
        return pairs;
    }

    const std::vector<std::string>* words_ = nullptr;
    std::size_t word_count_ = 0;
    std::size_t max_length_ = 0;
    int min_present_length_ = 0;
    std::vector<int> present_lengths_;
    std::vector<std::uint64_t> powers_;
    std::vector<std::uint64_t> inverse_powers_;
    ReversedHashIndex hash_index_;
    const std::string* current_word_ = nullptr;
    const char* current_data_ = nullptr;
    std::string_view current_view_;
    int current_length_ = 0;
    int current_index_ = 0;
    bool suffix_split_possible_ = false;
    bool prefix_split_possible_ = false;
    std::vector<std::uint64_t> scaled_;
    std::vector<std::uint64_t> found_pairs_;
    PalindromeRadii radii_;
};

}  // namespace

class Solution {
public:
    auto palindromePairs(std::vector<std::string>& words) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        PalindromePairSolver solver(words);
        return solver.solve();
    }
};
