#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr int digit_base = 10;

}  // namespace

class Solution {
public:
    auto multiply(std::string num1, std::string num2) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        if (num1 == "0" || num2 == "0") {
            return "0";
        }

        const std::size_t length1 = num1.size();
        const std::size_t length2 = num2.size();
        std::vector<int> digits(length1 + length2, 0);

        for (std::size_t offset1 = 0; offset1 < length1; ++offset1) {
            const std::size_t index1 = length1 - 1 - offset1;
            const int digit1 = num1.at(index1) - '0';
            for (std::size_t offset2 = 0; offset2 < length2; ++offset2) {
                const std::size_t index2 = length2 - 1 - offset2;
                const int digit2 = num2.at(index2) - '0';
                const std::size_t position = index1 + index2 + 1;
                const int accumulated = digits.at(position) + (digit1 * digit2);
                digits.at(position) = accumulated % digit_base;
                digits.at(position - 1) += accumulated / digit_base;
            }
        }

        std::string product;
        product.reserve(digits.size());
        for (const int digit : digits) {
            if (!product.empty() || digit != 0) {
                product.push_back(static_cast<char>('0' + digit));
            }
        }

        return product.empty() ? std::string("0") : product;
    }
};
