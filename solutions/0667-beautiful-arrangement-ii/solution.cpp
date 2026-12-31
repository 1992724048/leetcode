#include <cstddef>
#include <vector>

class Solution {
public:
    auto constructArray(int n, int k) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters, readability-identifier-length): LeetCode template fixes the non-static signature and parameter names
        std::vector<int> arrangement;
        arrangement.reserve(static_cast<std::size_t>(n));
        int low = 1;
        int high = k + 1;
        for (int step = 0; step <= k; ++step) {
            if (step % 2 == 0) {
                arrangement.push_back(low);
                ++low;
            } else {
                arrangement.push_back(high);
                --high;
            }
        }

        for (int value = k + 2; value <= n; ++value) {
            arrangement.push_back(value);
        }

        return arrangement;
    }
};
