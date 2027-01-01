#include <algorithm>
#include <array>
#include <vector>

class Solution {
public:
    auto numMovesStones(int a, int b, int c) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter names
        std::array<int, 3> positions{a, b, c};
        std::ranges::sort(positions);

        const int left_gap = positions[1] - positions[0];
        const int right_gap = positions[2] - positions[1];

        int min_moves = 2;
        if (left_gap == 1 && right_gap == 1) {
            min_moves = 0;
        } else if (left_gap <= 2 || right_gap <= 2) {
            min_moves = 1;
        }

        const int max_moves = positions[2] - positions[0] - 2;
        return {min_moves, max_moves};
    }
};
