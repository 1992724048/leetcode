#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>

namespace {

constexpr int decimal_base = 10;

}  // namespace

class Solution {
public:
    auto fractionToDecimal(int numerator, int denominator) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        if (numerator == 0) {
            return "0";
        }

        auto dividend = static_cast<std::int64_t>(numerator);
        auto divisor = static_cast<std::int64_t>(denominator);
        std::string result;

        if ((dividend < 0) != (divisor < 0)) {
            result.push_back('-');
        }

        dividend = dividend < 0 ? -dividend : dividend;
        divisor = divisor < 0 ? -divisor : divisor;

        result += std::to_string(dividend / divisor);
        std::int64_t remainder = dividend % divisor;
        if (remainder == 0) {
            return result;
        }

        result.push_back('.');
        std::unordered_map<std::int64_t, std::size_t> remainder_positions;

        while (remainder != 0) {
            const auto found = remainder_positions.find(remainder);
            if (found != remainder_positions.end()) {
                result.insert(found->second, 1, '(');
                result.push_back(')');
                break;
            }

            remainder_positions.emplace(remainder, result.size());
            remainder *= decimal_base;

            const auto digit = static_cast<int>(remainder / divisor);
            result.push_back(static_cast<char>('0' + digit));
            remainder %= divisor;
        }

        return result;
    }
};
