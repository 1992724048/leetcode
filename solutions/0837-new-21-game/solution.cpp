#include <cstddef>
#include <vector>

class Solution {
public:
    auto new21Game(int target, int stop_at, int max_points) -> double {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        if (stop_at == 0) {
            return 1.0;
        }

        const int max_score = stop_at + max_points;
        std::vector<double> probability(static_cast<std::size_t>(max_score), 0.0);
        for (int score = stop_at; score < max_score && score <= target; ++score) {
            probability[static_cast<std::size_t>(score)] = 1.0;
        }

        double window = 0.0;
        for (int score = stop_at; score < stop_at + max_points; ++score) {
            window += probability[static_cast<std::size_t>(score)];
        }

        for (int score = stop_at - 1; score >= 0; --score) {
            probability[static_cast<std::size_t>(score)] = window / max_points;
            window += probability[static_cast<std::size_t>(score)];
            const int leaving = score + max_points;
            window -= probability[static_cast<std::size_t>(leaving)];
        }

        return probability[0];
    }
};
