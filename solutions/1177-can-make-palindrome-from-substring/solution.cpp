#include <bit>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto canMakePaliQueries(std::string s, std::vector<std::vector<int>>& queries) -> std::vector<bool> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter and parameter name
        constexpr char first_letter = 'a';
        constexpr int replacement_divisor = 2;

        std::vector<unsigned> prefix_masks(s.size() + 1, 0);
        for (std::size_t index = 0; index < s.size(); ++index) {
            const unsigned letter_bit = 1U << static_cast<unsigned>(s[index] - first_letter);
            prefix_masks[index + 1] = prefix_masks[index] ^ letter_bit;
        }

        std::vector<bool> answers;
        answers.reserve(queries.size());
        for (const std::vector<int>& query : queries) {
            const auto left = static_cast<std::size_t>(query[0]);
            const auto right = static_cast<std::size_t>(query[1]);
            const int max_changes = query[2];
            const unsigned odd_mask = prefix_masks[right + 1] ^ prefix_masks[left];
            const int odd_letters = std::popcount(odd_mask);
            answers.push_back(odd_letters / replacement_divisor <= max_changes);
        }

        return answers;
    }
};
