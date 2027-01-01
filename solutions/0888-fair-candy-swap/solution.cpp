#include <cstdint>
#include <numeric>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto fairCandySwap(std::vector<int>& alice_sizes, std::vector<int>& bob_sizes) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        const std::int64_t alice_total = std::accumulate(alice_sizes.begin(), alice_sizes.end(), std::int64_t{0});
        const std::int64_t bob_total = std::accumulate(bob_sizes.begin(), bob_sizes.end(), std::int64_t{0});
        const std::int64_t half_gap = (bob_total - alice_total) / 2;

        const std::unordered_set<int> bob_boxes(bob_sizes.begin(), bob_sizes.end());
        for (const int alice_box : alice_sizes) {
            const std::int64_t bob_target = alice_box + half_gap;
            if (bob_boxes.contains(static_cast<int>(bob_target))) {
                return {alice_box, static_cast<int>(bob_target)};
            }
        }

        return {};
    }
};
