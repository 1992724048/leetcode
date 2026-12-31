#include <cmath>
#include <cstddef>
#include <vector>

namespace {

constexpr double target_value = 24.0;
constexpr double value_epsilon = 1e-6;

auto can_make_target(const std::vector<double>& values) -> bool {
    if (values.size() == 1) {
        return std::abs(values.front() - target_value) < value_epsilon;
    }

    const std::size_t count = values.size();
    for (std::size_t first = 0; first < count; ++first) {
        for (std::size_t second = first + 1; second < count; ++second) {
            std::vector<double> remaining;
            remaining.reserve(count - 1);
            for (std::size_t index = 0; index < count; ++index) {
                if (index != first && index != second) {
                    remaining.push_back(values[index]);
                }
            }

            const double left = values[first];
            const double right = values[second];
            std::vector<double> candidates{left + right, left - right, right - left, left * right};
            if (std::abs(right) > value_epsilon) {
                candidates.push_back(left / right);
            }
            if (std::abs(left) > value_epsilon) {
                candidates.push_back(right / left);
            }

            for (const double candidate : candidates) {
                remaining.push_back(candidate);
                if (can_make_target(remaining)) {
                    return true;
                }
                remaining.pop_back();
            }
        }
    }

    return false;
}

}  // namespace

class Solution {
public:
    auto judgePoint24(std::vector<int>& cards) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::vector<double> values(cards.begin(), cards.end());
        return can_make_target(values);
    }
};
