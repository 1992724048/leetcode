#include <cstdint>

class Solution {
public:
    auto clumsy(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        constexpr int kOperatorCount = 4;
        std::int64_t total = 0;
        std::int64_t term = n;

        for (int value = n - 1; value >= 1; --value) {
            const int step = (n - value - 1) % kOperatorCount;
            switch (step) {
            case 0:
                term *= value;
                break;
            case 1:
                term /= value;
                break;
            case 2:
                total += term;
                term = value;
                break;
            default:
                total += term;
                term = -value;
                break;
            }
        }

        return static_cast<int>(total + term);
    }
};
