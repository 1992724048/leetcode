#include <cstdint>
#include <limits>
#include <vector>

class Solution {
public:
    auto thirdMax(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        constexpr auto absent = std::numeric_limits<std::int64_t>::min();
        auto largest = absent;
        auto second_largest = absent;
        auto third_largest = absent;

        for (const int value : nums) {
            const auto candidate = static_cast<std::int64_t>(value);
            if (candidate == largest || candidate == second_largest || candidate == third_largest) {
                continue;
            }

            if (candidate > largest) {
                third_largest = second_largest;
                second_largest = largest;
                largest = candidate;
            } else if (candidate > second_largest) {
                third_largest = second_largest;
                second_largest = candidate;
            } else if (candidate > third_largest) {
                third_largest = candidate;
            }
        }

        return static_cast<int>(third_largest == absent ? largest : third_largest);
    }
};
