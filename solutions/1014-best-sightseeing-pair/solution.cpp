#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto maxScoreSightseeingPair(std::vector<int>& values) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int best_score = std::numeric_limits<int>::min();
        int best_left = values.front();

        for (std::size_t index = 1; index < values.size(); ++index) {
            const int position = static_cast<int>(index);
            best_score = std::max(best_score, best_left + values[index] - position);
            best_left = std::max(best_left, values[index] + position);
        }

        return best_score;
    }
};
