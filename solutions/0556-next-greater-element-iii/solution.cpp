#include <algorithm>
#include <cstddef>
#include <limits>
#include <string>

class Solution {
public:
    auto nextGreaterElement(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static signature and the parameter name
        std::string digits = std::to_string(n);
        const std::size_t length = digits.size();

        std::size_t pivot = length - 1;
        while (pivot > 0 && digits.at(pivot - 1) >= digits.at(pivot)) {
            --pivot;
        }
        if (pivot == 0) {
            return -1;
        }

        const std::size_t pivot_index = pivot - 1;
        std::size_t swap_index = length - 1;
        while (digits.at(swap_index) <= digits.at(pivot_index)) {
            --swap_index;
        }

        std::swap(digits.at(pivot_index), digits.at(swap_index));
        std::reverse(digits.begin() + static_cast<std::ptrdiff_t>(pivot), digits.end());

        const auto candidate = std::stoll(digits);
        if (candidate > std::numeric_limits<int>::max()) {
            return -1;
        }

        return static_cast<int>(candidate);
    }
};
