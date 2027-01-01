#include <algorithm>
#include <cstddef>
#include <set>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    auto numSpecialEquivGroups(std::vector<std::string>& words) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        std::set<std::string> groups;

        for (const std::string& word : words) {
            std::string even_letters;
            std::string odd_letters;
            for (std::size_t i = 0; i < word.size(); ++i) {
                if (i % 2 == 0) {
                    even_letters.push_back(word[i]);
                } else {
                    odd_letters.push_back(word[i]);
                }
            }

            std::ranges::sort(even_letters);
            std::ranges::sort(odd_letters);
            even_letters.push_back('|');
            even_letters += odd_letters;
            groups.insert(std::move(even_letters));
        }

        return static_cast<int>(groups.size());
    }
};
