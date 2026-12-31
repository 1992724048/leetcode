#include <cstddef>
#include <string>
#include <utility>

class Solution {
public:
    auto maximumSwap(int num) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::string digits = std::to_string(num);
        const std::size_t length = digits.size();
        for (std::size_t index = 0; index < length; ++index) {
            std::size_t best = index;
            for (std::size_t other = length - 1; other > index; --other) {
                if (digits[other] > digits[best]) {
                    best = other;
                }
            }

            if (best != index) {
                std::swap(digits[index], digits[best]);
                break;
            }
        }

        return std::stoi(digits);
    }
};
