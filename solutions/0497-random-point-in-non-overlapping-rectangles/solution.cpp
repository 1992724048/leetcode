#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

namespace {

struct Rectangle {
    int left;
    int bottom;
    int right;
    int top;
};

}  // namespace

class Solution {
public:
    Solution(std::vector<std::vector<int>>& rects) {  // NOLINT(readability-non-const-parameter): LeetCode template fixes the constructor parameter type
        std::int64_t cumulative_points = 0;
        rects_.reserve(rects.size());
        cumulative_points_.reserve(rects.size());

        for (const std::vector<int>& rect : rects) {
            const Rectangle bounds{
                .left = rect.at(0),
                .bottom = rect.at(1),
                .right = rect.at(2),
                .top = rect.at(3),
            };
            const std::int64_t width = static_cast<std::int64_t>(bounds.right) - bounds.left + 1;
            const std::int64_t height = static_cast<std::int64_t>(bounds.top) - bounds.bottom + 1;
            cumulative_points += width * height;

            rects_.push_back(bounds);
            cumulative_points_.push_back(cumulative_points);
        }
    }

    auto pick() -> std::vector<int> {
        std::uniform_int_distribution<std::int64_t> distribution(0, cumulative_points_.back() - 1);
        const std::int64_t point_index = distribution(generator_);

        const auto upper = std::ranges::upper_bound(cumulative_points_, point_index);
        const std::size_t rect_index = static_cast<std::size_t>(upper - cumulative_points_.begin());
        const std::int64_t previous_points = rect_index == 0 ? 0 : cumulative_points_.at(rect_index - 1);

        const Rectangle& bounds = rects_.at(rect_index);
        const std::int64_t width = static_cast<std::int64_t>(bounds.right) - bounds.left + 1;
        const std::int64_t offset = point_index - previous_points;

        const int point_x = bounds.left + static_cast<int>(offset % width);
        const int point_y = bounds.bottom + static_cast<int>(offset / width);
        return {point_x, point_y};
    }

private:
    std::vector<Rectangle> rects_;
    std::vector<std::int64_t> cumulative_points_;
    std::mt19937 generator_{std::random_device{}()};
};
