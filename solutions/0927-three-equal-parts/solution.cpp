#include <cstddef>
#include <vector>

class Solution {
public:
    auto threeEqualParts(std::vector<int>& arr) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t length = arr.size();
        int total_ones = 0;
        for (const int value : arr) {
            total_ones += value;
        }

        if (total_ones == 0) {
            return {0, static_cast<int>(length) - 1};
        }

        if (total_ones % 3 != 0) {
            return {-1, -1};
        }

        const int ones_per_part = total_ones / 3;
        std::size_t first_one = 0;
        std::size_t second_one = 0;
        std::size_t third_one = 0;
        int seen = 0;

        for (std::size_t index = 0; index < length; ++index) {
            if (arr[index] == 0) {
                continue;
            }

            ++seen;
            if (seen == 1) {
                first_one = index;
            }
            if (seen == ones_per_part + 1) {
                second_one = index;
            }
            if (seen == (2 * ones_per_part) + 1) {
                third_one = index;
            }
        }

        const std::size_t part_length = length - third_one;
        if (second_one < first_one + part_length || third_one < second_one + part_length) {
            return {-1, -1};
        }

        for (std::size_t offset = 0; offset < part_length; ++offset) {
            const int pattern = arr[third_one + offset];
            const bool first_matches = arr[first_one + offset] == pattern;
            const bool second_matches = arr[second_one + offset] == pattern;

            if (!first_matches || !second_matches) {
                return {-1, -1};
            }
        }

        const auto first_end = static_cast<int>(first_one + part_length - 1);
        const auto second_end = static_cast<int>(second_one + part_length);
        return {first_end, second_end};
    }
};
