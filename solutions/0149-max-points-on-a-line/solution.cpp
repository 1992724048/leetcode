#include <algorithm>
#include <cstdint>
#include <numeric>
#include <unordered_map>
#include <vector>

namespace {

constexpr unsigned int high_word_shift = 32;

auto make_slope_key(const int delta_x, const int delta_y) -> std::uint64_t {  // NOLINT(bugprone-easily-swappable-parameters): the ordered pair (delta_x, delta_y) defines the slope, swapping changes it
    const int divisor = std::gcd(delta_x, delta_y);
    int norm_x = delta_x / divisor;
    int norm_y = delta_y / divisor;

    if (norm_x < 0 || (norm_x == 0 && norm_y < 0)) {
        norm_x = -norm_x;
        norm_y = -norm_y;
    }

    return (static_cast<std::uint64_t>(static_cast<std::uint32_t>(norm_x)) << high_word_shift) |
           static_cast<std::uint64_t>(static_cast<std::uint32_t>(norm_y));
}

}  // namespace

class Solution {
public:
    auto maxPoints(std::vector<std::vector<int>>& points) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int total = static_cast<int>(points.size());
        if (total < 2) {
            return total;
        }

        int best = 2;
        for (int i = 0; i < total; ++i) {
            std::unordered_map<std::uint64_t, int> slope_counts;
            int anchor_best = 0;

            for (int j = i + 1; j < total; ++j) {
                const int delta_x = points[j][0] - points[i][0];
                const int delta_y = points[j][1] - points[i][1];
                const int count = ++slope_counts[make_slope_key(delta_x, delta_y)];
                anchor_best = std::max(anchor_best, count);
            }

            best = std::max(best, anchor_best + 1);
        }

        return best;
    }
};
