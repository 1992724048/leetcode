#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace {

using ReversedIndex = std::unordered_map<std::string_view, std::vector<int>>;

struct PalindromeRadii {
    std::vector<int> odd;
    std::vector<int> even;
};

auto as_index(const int value) -> std::size_t {
    return static_cast<std::size_t>(value);
}

auto odd_palindrome_radii(const std::string& text) -> std::vector<int> {
    const int length = static_cast<int>(text.size());
    std::vector<int> radii(as_index(length), 0);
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

    return radii;
}

auto even_palindrome_radii(const std::string& text) -> std::vector<int> {
    const int length = static_cast<int>(text.size());
    std::vector<int> radii(as_index(length), 0);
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

    return radii;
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

void append_matching_pairs(const ReversedIndex& reversed_index, const std::string_view key, const int current_index, const bool current_is_left, std::vector<std::vector<int>>& pairs) {
    const auto found = reversed_index.find(key);
    if (found == reversed_index.end()) {
        return;
    }

    for (const int other : found->second) {
        if (other == current_index) {
            continue;
        }

        if (current_is_left) {
            pairs.push_back({current_index, other});
        } else {
            pairs.push_back({other, current_index});
        }
    }
}

void collect_pairs_for_word(const ReversedIndex& reversed_index, const std::string& word, const int index, std::vector<std::vector<int>>& pairs) {
    const int length = static_cast<int>(word.size());
    const PalindromeRadii radii{.odd = odd_palindrome_radii(word), .even = even_palindrome_radii(word)};
    const std::string_view word_view(word);

    for (int split = 0; split <= length; ++split) {
        if (is_suffix_palindrome(split, length, radii)) {
            append_matching_pairs(reversed_index, word_view.substr(0, as_index(split)), index, true, pairs);
        }

        if (split > 0 && is_prefix_palindrome(split, radii)) {
            append_matching_pairs(reversed_index, word_view.substr(as_index(split)), index, false, pairs);
        }
    }
}

}  // namespace

class Solution {
public:
    auto palindromePairs(std::vector<std::string>& words) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t word_count = words.size();
        std::vector<std::string> reversed_words;
        reversed_words.reserve(word_count);
        for (const std::string& word : words) {
            reversed_words.emplace_back(word.rbegin(), word.rend());
        }

        ReversedIndex reversed_index;
        for (std::size_t index = 0; index < word_count; ++index) {
            reversed_index[reversed_words[index]].push_back(static_cast<int>(index));
        }

        std::vector<std::vector<int>> pairs;
        for (std::size_t index = 0; index < word_count; ++index) {
            collect_pairs_for_word(reversed_index, words[index], static_cast<int>(index), pairs);
        }

        std::ranges::sort(pairs);
        return pairs;
    }
};
