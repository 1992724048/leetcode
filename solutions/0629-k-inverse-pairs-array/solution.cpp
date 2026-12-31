#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto kInversePairs(int n, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters, readability-identifier-length): LeetCode template requires a non-static member function with these parameter names
        constexpr int modulus = 1000000007;
        if (k == 0) {
            return 1;
        }

        const auto width = static_cast<std::size_t>(k) + 1;
        std::vector<int> previous(width, 0);
        std::vector<int> current(width, 0);
        previous[0] = 1;

        for (int count = 1; count <= n; ++count) {
            current[0] = 1;
            for (int pairs = 1; pairs <= k; ++pairs) {
                const auto index = static_cast<std::size_t>(pairs);
                long long value = static_cast<long long>(current[index - 1]) + previous[index];
                if (pairs >= count) {
                    value -= previous[index - static_cast<std::size_t>(count)];
                }

                value %= modulus;
                if (value < 0) {
                    value += modulus;
                }
                current[index] = static_cast<int>(value);
            }

            std::swap(previous, current);
        }

        return previous[static_cast<std::size_t>(k)];
    }
};
