#include <cstddef>
#include <vector>

namespace {

constexpr std::size_t fifth_segment_offset = 5;

auto crosses_third_segment_back(const std::vector<int>& distance, const std::size_t index) -> bool {
    return distance[index] >= distance[index - 2] && distance[index - 1] <= distance[index - 3];
}

auto crosses_fourth_segment_back(const std::vector<int>& distance, const std::size_t index) -> bool {
    return index >= 4 && distance[index - 1] == distance[index - 3]
        && distance[index] + distance[index - 4] >= distance[index - 2];
}

auto crosses_fifth_segment_back(const std::vector<int>& distance, const std::size_t index) -> bool {
    return index >= fifth_segment_offset && distance[index - 2] >= distance[index - 4]
        && distance[index] + distance[index - 4] >= distance[index - 2]
        && distance[index - 1] + distance[index - fifth_segment_offset] >= distance[index - 3]
        && distance[index - 1] <= distance[index - 3];
}

}  // namespace

class Solution {
public:
    auto isSelfCrossing(std::vector<int>& distance) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        for (std::size_t index = 3; index < distance.size(); ++index) {
            if (crosses_third_segment_back(distance, index) || crosses_fourth_segment_back(distance, index)
                || crosses_fifth_segment_back(distance, index)) {
                return true;
            }
        }

        return false;
    }
};
