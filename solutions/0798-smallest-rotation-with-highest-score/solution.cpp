#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

auto add_score_range(std::vector<int>& delta, const std::size_t first, const std::size_t last) -> void {  // NOLINT(bugprone-easily-swappable-parameters): the range bounds come from one call site whose order is fixed
    ++delta[first];
    --delta[last + 1];
}

}  // namespace

class Solution {
public:
    auto bestRotation(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and parameter type
        const std::size_t length = nums.size();
        std::vector<int> delta(length + 1, 0);

        for (std::size_t index = 0; index < length; ++index) {
            const auto value = static_cast<std::size_t>(nums[index]);
            if (index >= value) {
                add_score_range(delta, 0, index - value);
            }
            if (index + 1 < length) {
                const std::size_t upper = std::min(length - 1, index + length - value);
                add_score_range(delta, index + 1, upper);
            }
        }

        int best_rotation = 0;
        int best_score = 0;
        int score = 0;
        for (std::size_t rotation = 0; rotation < length; ++rotation) {
            score += delta[rotation];
            if (score > best_score) {
                best_score = score;
                best_rotation = static_cast<int>(rotation);
            }
        }

        return best_rotation;
    }
};
