#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto minScoreTriangulation(std::vector<int>& values) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = values.size();
        std::vector<std::vector<int>> scores(count, std::vector<int>(count, 0));

        for (std::size_t span = 2; span < count; ++span) {
            for (std::size_t left = 0; left + span < count; ++left) {
                const std::size_t right = left + span;
                int best = std::numeric_limits<int>::max();
                for (std::size_t middle = left + 1; middle < right; ++middle) {
                    const int candidate = scores[left][middle] + scores[middle][right]
                        + (values[left] * values[middle] * values[right]);
                    best = std::min(best, candidate);
                }
                scores[left][right] = best;
            }
        }

        return scores[0][count - 1];
    }
};
