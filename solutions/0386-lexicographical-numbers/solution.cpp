#include <cstddef>
#include <vector>

namespace {

constexpr int decimal_base = 10;
constexpr int max_digit = 9;

}  // namespace

class Solution {
public:
    auto lexicalOrder(int n) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const auto total = static_cast<std::size_t>(n);
        std::vector<int> numbers;
        numbers.reserve(total);

        int current = 1;
        for (std::size_t index = 0; index < total; ++index) {
            numbers.push_back(current);
            if (current <= n / decimal_base) {
                current *= decimal_base;
            } else {
                while (current % decimal_base == max_digit || current + 1 > n) {
                    current /= decimal_base;
                }

                ++current;
            }
        }

        return numbers;
    }
};
