#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

constexpr std::uint64_t kHashBase = 0x9E3779B97F4A7C15ULL;
constexpr std::uint64_t kHashMultiplier = 0x517CC1B727220A95ULL;
constexpr std::size_t kMinHashCapacity = 16;

struct HashSlot {
    std::uint64_t key;
    int head;
};

class ReversedHashIndex {
public:
    explicit ReversedHashIndex(const std::size_t count) {
        std::size_t capacity = kMinHashCapacity;
        while (capacity < (count * 2) + 1) {
            capacity *= 2;
        }

        slots_.assign(capacity, HashSlot{.key = 0, .head = -1});
        next_.assign(count, -1);
        mask_ = capacity - 1;
        slot_shift_ = static_cast<unsigned>(std::numeric_limits<std::uint64_t>::digits - std::countr_zero(capacity));
    }

    void insert(const std::uint64_t hash, const int index) {  // NOLINT(bugprone-easily-swappable-parameters): hash and index are distinct word key/value roles fixed by the caller
        std::size_t slot = slot_of(hash);
        while (slots_[slot].head >= 0 && slots_[slot].key != hash) {
            slot = (slot + 1) & mask_;
        }

        if (slots_[slot].head < 0) {
            slots_[slot].key = hash;
        }

        next_[static_cast<std::size_t>(index)] = slots_[slot].head;
        slots_[slot].head = index;
    }

    [[nodiscard]] auto find_head(const std::uint64_t hash) const -> int {
        std::size_t slot = slot_of(hash);
        while (slots_[slot].head >= 0) {
            if (slots_[slot].key == hash) {
                return slots_[slot].head;
            }
            slot = (slot + 1) & mask_;
        }
        return -1;
    }

    [[nodiscard]] auto next(const int index) const -> int {
        return next_[static_cast<std::size_t>(index)];
    }

private:
    [[nodiscard]] auto slot_of(const std::uint64_t hash) const -> std::size_t {
        return static_cast<std::size_t>((hash * kHashMultiplier) >> slot_shift_);
    }

    std::vector<HashSlot> slots_;
    std::vector<int> next_;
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
    int left = 0;
    int right = -1;

    for (int center = 0; center < length; ++center) {
        int radius = 1;
        if (center <= right) {
            const int mirrored = left + right - center;
            radius = std::min(radii[as_index(mirrored)], right - center + 1);
        }

        while (center - radius >= 0 && center + radius < length
            && text[as_index(center - radius)] == text[as_index(center + radius)]) {
            ++radius;
        }

        radii[as_index(center)] = radius;
        if (center + radius - 1 > right) {
            left = center - radius + 1;
            right = center + radius - 1;
        }
    }
}

void even_palindrome_radii(const std::string& text, std::vector<int>& radii) {
    const int length = static_cast<int>(text.size());
    radii.resize(as_index(length));
    int left = 0;
    int right = -1;

    for (int center = 0; center < length; ++center) {
        int radius = 0;
        if (center <= right) {
            const int mirrored = left + right - center + 1;
            radius = std::min(radii[as_index(mirrored)], right - center + 1);
        }

        while (center - radius - 1 >= 0 && center + radius < length
            && text[as_index(center - radius - 1)] == text[as_index(center + radius)]) {
            ++radius;
        }

        radii[as_index(center)] = radius;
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

void append_matches(const std::vector<std::string>& reversed_words, const ReversedHashIndex& hash_index, const std::uint64_t hash, const std::string_view piece, const int current_index, const bool current_is_left, std::vector<std::pair<int, int>>& pairs) {
    for (int other = hash_index.find_head(hash); other >= 0; other = hash_index.next(other)) {
        if (other == current_index) {
            continue;
        }

        if (piece != std::string_view(reversed_words[as_index(other)])) {
            continue;
        }

        if (current_is_left) {
            pairs.emplace_back(current_index, other);
        } else {
            pairs.emplace_back(other, current_index);
        }
    }
}

}  // namespace

class Solution {
public:
    auto palindromePairs(std::vector<std::string>& words) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t word_count = words.size();
        std::size_t max_length = 0;
        std::size_t prefix_cell_count = 0;
        for (const std::string& word : words) {
            max_length = std::max(max_length, word.size());
            prefix_cell_count += word.size() + 1;
        }

        std::vector<std::uint64_t> powers(max_length + 1, 1);
        for (std::size_t length = 1; length <= max_length; ++length) {
            powers[length] = powers[length - 1] * kHashBase;
        }

        std::vector<std::uint8_t> length_present(max_length + 1, 0);
        for (const std::string& word : words) {
            length_present[word.size()] = 1;
        }

        std::vector<std::string> reversed_words;
        reversed_words.reserve(word_count);
        for (const std::string& word : words) {
            reversed_words.emplace_back(word.rbegin(), word.rend());
        }

        std::vector<std::uint64_t> prefix_hashes(prefix_cell_count);
        std::vector<std::size_t> prefix_offsets(word_count);
        std::vector<std::uint64_t> reversed_hashes(word_count);
        std::size_t cursor = 0;
        for (std::size_t index = 0; index < word_count; ++index) {
            const std::string& word = words[index];
            prefix_offsets[index] = cursor;
            prefix_hashes[cursor] = 0;
            ++cursor;
            std::uint64_t hash = 0;
            std::uint64_t reversed_hash = 0;
            std::size_t position = 0;
            for (const char character : word) {
                const auto code = static_cast<std::uint64_t>(static_cast<unsigned char>(character));
                hash = (hash * kHashBase) + code;
                reversed_hash += (code * powers[position]);
                prefix_hashes[cursor] = hash;
                ++cursor;
                ++position;
            }
            reversed_hashes[index] = reversed_hash;
        }

        ReversedHashIndex hash_index(word_count);
        for (std::size_t index = 0; index < word_count; ++index) {
            hash_index.insert(reversed_hashes[index], static_cast<int>(index));
        }

        std::vector<std::pair<int, int>> found_pairs;
        found_pairs.reserve(word_count * 2);
        PalindromeRadii radii;
        for (std::size_t index = 0; index < word_count; ++index) {
            const std::string& word = words[index];
            const int length = static_cast<int>(word.size());
            odd_palindrome_radii(word, radii.odd);
            even_palindrome_radii(word, radii.even);

            const std::uint64_t* const prefix = prefix_hashes.data() + prefix_offsets[index];
            const std::string_view word_view(word);
            for (int split = 0; split <= length; ++split) {
                if (length_present[as_index(split)] != 0 && is_suffix_palindrome(split, length, radii)) {
                    append_matches(reversed_words, hash_index, prefix[split],
                        word_view.substr(0, as_index(split)), static_cast<int>(index), true, found_pairs);
                }

                if (split > 0 && is_prefix_palindrome(split, radii)) {
                    const int key_length = length - split;
                    if (length_present[as_index(key_length)] != 0) {
                        const std::uint64_t suffix_hash = prefix[length] - (prefix[split] * powers[as_index(key_length)]);
                        append_matches(reversed_words, hash_index, suffix_hash,
                            word_view.substr(as_index(split)), static_cast<int>(index), false, found_pairs);
                    }
                }
            }
        }

        std::ranges::sort(found_pairs);
        std::vector<std::vector<int>> pairs;
        pairs.reserve(found_pairs.size());
        for (const auto& [left_index, right_index] : found_pairs) {
            pairs.push_back({left_index, right_index});
        }
        return pairs;
    }
};
