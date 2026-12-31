#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Solution {
public:
    auto groupAnagrams(std::vector<std::string>& strs) -> std::vector<std::vector<std::string>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<std::string, std::size_t> group_of_key;
        std::vector<std::vector<std::string>> groups;

        for (const auto& word : strs) {
            std::string key = word;
            std::ranges::sort(key);

            const auto [iterator, inserted] = group_of_key.try_emplace(std::move(key), groups.size());
            if (inserted) {
                groups.emplace_back();
            }

            groups[iterator->second].push_back(word);
        }

        return groups;
    }
};
