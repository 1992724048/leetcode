#include <cstddef>
#include <vector>

class Solution {
public:
    auto relativeSortArray(std::vector<int>& arr1, std::vector<int>& arr2) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int max_value = 1000;
        const auto value_table_size = static_cast<std::size_t>(max_value) + 1;
        std::vector<int> counts(value_table_size, 0);
        std::vector<bool> in_second(value_table_size, false);

        for (const int value : arr1) {
            ++counts[static_cast<std::size_t>(value)];
        }
        for (const int value : arr2) {
            in_second[static_cast<std::size_t>(value)] = true;
        }

        std::vector<int> result;
        result.reserve(arr1.size());
        for (const int value : arr2) {
            const auto slot = static_cast<std::size_t>(value);
            for (int repeat = 0; repeat < counts[slot]; ++repeat) {
                result.push_back(value);
            }
        }
        for (int value = 0; value <= max_value; ++value) {
            const auto slot = static_cast<std::size_t>(value);
            if (in_second[slot]) {
                continue;
            }
            for (int repeat = 0; repeat < counts[slot]; ++repeat) {
                result.push_back(value);
            }
        }

        return result;
    }
};
