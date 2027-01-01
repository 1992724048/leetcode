#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <map>
#include <vector>

class Solution {
public:
    auto canReorderDoubled(std::vector<int>& arr) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::map<int, int> counts;
        for (const int value : arr) {
            ++counts[value];
        }

        std::vector<int> ordered_values;
        ordered_values.reserve(counts.size());
        for (const auto& entry : counts) {
            ordered_values.push_back(entry.first);
        }

        std::ranges::sort(ordered_values, [](const int first, const int second) -> bool {
            return std::abs(first) < std::abs(second);
        });

        for (const int value : ordered_values) {
            const auto current = counts.find(value);
            if (current == counts.end() || current->second == 0) {
                continue;
            }

            const int count = current->second;
            if (value == 0) {
                if (count % 2 != 0) {
                    return false;
                }
                current->second = 0;
                continue;
            }

            const auto doubled = counts.find(value * 2);
            if (doubled == counts.end() || doubled->second < count) {
                return false;
            }

            doubled->second -= count;
            current->second = 0;
        }

        return true;
    }
};
