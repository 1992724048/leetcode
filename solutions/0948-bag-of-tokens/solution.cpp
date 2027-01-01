#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto bagOfTokensScore(std::vector<int>& tokens, int power) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(tokens);
        std::size_t left = 0;
        std::size_t right = tokens.size();
        int score = 0;
        int best_score = 0;

        while (left < right) {
            if (power >= tokens[left]) {
                power -= tokens[left];
                ++score;
                ++left;
                best_score = std::max(best_score, score);
            } else if (score > 0) {
                --right;
                power += tokens[right];
                --score;
            } else {
                break;
            }
        }

        return best_score;
    }
};
