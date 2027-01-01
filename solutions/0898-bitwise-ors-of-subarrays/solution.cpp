#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto subarrayBitwiseORs(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_set<std::uint32_t> distinct;
        distinct.reserve(arr.size() * 4);
        std::vector<std::uint32_t> ending;

        for (const int raw_value : arr) {
            const auto value = static_cast<std::uint32_t>(raw_value);
            std::vector<std::uint32_t> next_ending;
            next_ending.reserve(ending.size() + 1);
            next_ending.push_back(value);
            for (const std::uint32_t combined : ending) {
                next_ending.push_back(combined | value);
            }

            std::ranges::sort(next_ending);
            const auto unique_range = std::ranges::unique(next_ending);
            next_ending.erase(unique_range.begin(), next_ending.end());
            for (const std::uint32_t combined : next_ending) {
                distinct.insert(combined);
            }
            ending = std::move(next_ending);
        }

        return static_cast<int>(distinct.size());
    }
};
