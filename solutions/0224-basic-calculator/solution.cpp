#include <cstdint>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    auto calculate(std::string s) -> int {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param, readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter, and parameter name
        constexpr std::int64_t base = 10;
        std::vector<std::pair<std::int64_t, int>> frames;
        std::int64_t total = 0;
        std::int64_t number = 0;
        int sign = 1;

        for (const char symbol : s) {
            if (symbol >= '0' && symbol <= '9') {
                number = (number * base) + (symbol - '0');
            } else if (symbol == '+' || symbol == '-') {
                total += static_cast<std::int64_t>(sign) * number;
                number = 0;
                sign = symbol == '+' ? 1 : -1;
            } else if (symbol == '(') {
                frames.emplace_back(total, sign);
                total = 0;
                number = 0;
                sign = 1;
            } else if (symbol == ')') {
                total += static_cast<std::int64_t>(sign) * number;
                number = 0;

                const auto [outer_total, outer_sign] = frames.back();
                frames.pop_back();
                total = outer_total + (static_cast<std::int64_t>(outer_sign) * total);
                sign = 1;
            }
        }

        return static_cast<int>(total + (static_cast<std::int64_t>(sign) * number));
    }
};
