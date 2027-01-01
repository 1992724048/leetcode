#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto longestStrChain(std::vector<std::string>& words) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(words, [](const std::string& left, const std::string& right) -> bool {
            return left.size() < right.size();
        });

        std::unordered_map<std::string, int> chain_lengths;
        chain_lengths.reserve(words.size() * 2);
        int longest_chain = 0;
        for (const std::string& word : words) {
            int best_chain = 1;
            for (std::size_t index = 0; index < word.size(); ++index) {
                const std::string shorter = word.substr(0, index) + word.substr(index + 1);
                const auto found = chain_lengths.find(shorter);
                if (found != chain_lengths.end()) {
                    best_chain = std::max(best_chain, found->second + 1);
                }
            }

            chain_lengths[word] = best_chain;
            longest_chain = std::max(longest_chain, best_chain);
        }

        return longest_chain;
    }
};
