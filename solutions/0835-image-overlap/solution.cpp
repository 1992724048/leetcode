#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto largestOverlap(std::vector<std::vector<int>>& img1, std::vector<std::vector<int>>& img2) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        const std::vector<std::pair<int, int>> first_ones = collect_ones(img1);
        const std::vector<std::pair<int, int>> second_ones = collect_ones(img2);

        std::vector<std::pair<int, int>> offsets;
        offsets.reserve(first_ones.size() * second_ones.size());
        for (const auto& first : first_ones) {
            for (const auto& second : second_ones) {
                offsets.emplace_back(second.first - first.first, second.second - first.second);
            }
        }
        std::ranges::sort(offsets);

        int best = 0;
        int current = 0;
        for (std::size_t index = 0; index < offsets.size(); ++index) {
            if (index > 0 && offsets[index] == offsets[index - 1]) {
                ++current;
            } else {
                current = 1;
            }
            best = std::max(best, current);
        }

        return best;
    }

private:
    static auto collect_ones(const std::vector<std::vector<int>>& image) -> std::vector<std::pair<int, int>> {
        std::vector<std::pair<int, int>> ones;
        const int side = static_cast<int>(image.size());
        for (int row = 0; row < side; ++row) {
            for (int column = 0; column < side; ++column) {
                if (image[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)] == 1) {
                    ones.emplace_back(row, column);
                }
            }
        }
        return ones;
    }
};
