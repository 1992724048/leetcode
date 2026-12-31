#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto nthUglyNumber(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const auto count = static_cast<std::size_t>(n);
        std::vector<int> ugly_numbers(count, 1);
        std::size_t index_two = 0;
        std::size_t index_three = 0;
        std::size_t index_five = 0;

        for (std::size_t index = 1; index < count; ++index) {
            const int candidate_two = ugly_numbers[index_two] * 2;
            const int candidate_three = ugly_numbers[index_three] * 3;
            const int candidate_five = ugly_numbers[index_five] * 5;
            const int next_ugly = std::min({candidate_two, candidate_three, candidate_five});
            ugly_numbers[index] = next_ugly;

            if (next_ugly == candidate_two) {
                ++index_two;
            }

            if (next_ugly == candidate_three) {
                ++index_three;
            }

            if (next_ugly == candidate_five) {
                ++index_five;
            }
        }

        return ugly_numbers[count - 1];
    }
};
