#include <utility>
#include <vector>

namespace {

constexpr int decimal_base = 10;
constexpr int max_digit = 9;

}  // namespace

class Solution {
public:
    auto numsSameConsecDiff(int n, int k) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names/order
        std::vector<int> current;
        for (int digit = 1; digit <= max_digit; ++digit) {
            current.push_back(digit);
        }

        for (int length = 2; length <= n; ++length) {
            std::vector<int> next_values;
            for (const int value : current) {
                const int last_digit = value % decimal_base;
                if (last_digit + k <= max_digit) {
                    next_values.push_back((value * decimal_base) + last_digit + k);
                }
                if (k != 0 && last_digit - k >= 0) {
                    next_values.push_back((value * decimal_base) + last_digit - k);
                }
            }
            current = std::move(next_values);
        }

        return current;
    }
};
