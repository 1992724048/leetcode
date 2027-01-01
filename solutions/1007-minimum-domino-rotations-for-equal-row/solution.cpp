#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

namespace {

constexpr int kImpossibleRotations = std::numeric_limits<int>::max() / 2;

auto min_rotations_for_face(const std::vector<int>& tops, const std::vector<int>& bottoms, int face) -> int {
    int top_rotations = 0;
    int bottom_rotations = 0;

    for (std::size_t index = 0; index < tops.size(); ++index) {
        if (tops[index] != face && bottoms[index] != face) {
            return kImpossibleRotations;
        }

        if (tops[index] != face) {
            ++top_rotations;
        }
        if (bottoms[index] != face) {
            ++bottom_rotations;
        }
    }

    return std::min(top_rotations, bottom_rotations);
}

}  // namespace

class Solution {
public:
    auto minDominoRotations(std::vector<int>& tops, std::vector<int>& bottoms) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these parameter names and order
        const int answer = std::min(min_rotations_for_face(tops, bottoms, tops.front()), min_rotations_for_face(tops, bottoms, bottoms.front()));
        if (answer >= kImpossibleRotations) {
            return -1;
        }

        return answer;
    }
};
