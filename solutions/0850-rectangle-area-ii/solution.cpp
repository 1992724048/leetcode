#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace {

constexpr long long kModulo = 1'000'000'007LL;

auto covered_length(std::vector<std::pair<int, int>>& intervals) -> long long {
    if (intervals.empty()) {
        return 0;
    }

    std::ranges::sort(intervals);
    long long covered = 0;
    int current_start = intervals.front().first;
    int current_end = intervals.front().second;

    for (std::size_t index = 1; index < intervals.size(); ++index) {
        const auto [start, end] = intervals[index];
        if (start <= current_end) {
            current_end = std::max(current_end, end);
        } else {
            covered += static_cast<long long>(current_end) - current_start;
            current_start = start;
            current_end = end;
        }
    }

    covered += static_cast<long long>(current_end) - current_start;
    return covered;
}

}  // namespace

class Solution {
public:
    auto rectangleArea(std::vector<std::vector<int>>& rectangles) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> x_coords;
        x_coords.reserve(rectangles.size() * 2);
        for (const auto& rectangle : rectangles) {
            x_coords.push_back(rectangle[0]);
            x_coords.push_back(rectangle[2]);
        }

        std::ranges::sort(x_coords);
        const auto duplicates = std::ranges::unique(x_coords);
        x_coords.erase(duplicates.begin(), duplicates.end());

        long long total = 0;
        for (std::size_t index = 0; index + 1 < x_coords.size(); ++index) {
            const int left = x_coords[index];
            const int right = x_coords[index + 1];
            std::vector<std::pair<int, int>> intervals;
            for (const auto& rectangle : rectangles) {
                if (rectangle[0] <= left && right <= rectangle[2]) {
                    intervals.emplace_back(rectangle[1], rectangle[3]);
                }
            }

            const long long width = static_cast<long long>(right) - left;
            const long long height = covered_length(intervals);
            total = (total + ((width % kModulo) * (height % kModulo))) % kModulo;
        }

        return static_cast<int>(total);
    }
};
