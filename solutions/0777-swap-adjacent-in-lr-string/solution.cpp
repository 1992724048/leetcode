#include <cstddef>
#include <string>

class Solution {
public:
    auto canTransform(std::string start, std::string result) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and by-value parameters
        const std::size_t length = start.size();
        std::size_t start_index = 0;
        std::size_t result_index = 0;

        while (true) {
            while (start_index < length && start[start_index] == 'X') {
                ++start_index;
            }
            while (result_index < length && result[result_index] == 'X') {
                ++result_index;
            }

            if (start_index == length || result_index == length) {
                return start_index == length && result_index == length;
            }
            if (start[start_index] != result[result_index]) {
                return false;
            }
            if (start[start_index] == 'L' && start_index < result_index) {
                return false;
            }
            if (start[start_index] == 'R' && start_index > result_index) {
                return false;
            }

            ++start_index;
            ++result_index;
        }
    }
};
