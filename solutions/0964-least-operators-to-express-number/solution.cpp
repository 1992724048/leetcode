#include <algorithm>
#include <map>
#include <utility>

namespace {

auto place_weight(int position) -> int {
    return position == 0 ? 2 : position;
}

class ExpressionCostSolver {
public:
    explicit ExpressionCostSolver(int base) : base_(base) {}

    auto minimum_weight(long long value, int position) -> int {  // NOLINT(bugprone-easily-swappable-parameters): value is the remaining amount and position is the current exponent of the base
        if (value == 0) {
            return 0;
        }
        if (value == 1) {
            return place_weight(position);
        }
        const std::pair<long long, int> key{value, position};
        const auto found = memo_.find(key);
        if (found != memo_.end()) {
            return found->second;
        }

        const int digit = static_cast<int>(value % base_);
        int weight = 0;
        if (digit == 0) {
            weight = minimum_weight(value / base_, position + 1);
        } else {
            const int position_cost = place_weight(position);
            const int round_down = (digit * position_cost)
                + minimum_weight((value - digit) / base_, position + 1);
            const int round_up = ((base_ - digit) * position_cost)
                + minimum_weight((value + base_ - digit) / base_, position + 1);
            weight = std::min(round_down, round_up);
        }

        memo_.emplace(key, weight);
        return weight;
    }

private:
    int base_;
    std::map<std::pair<long long, int>, int> memo_;
};

}  // namespace

class Solution {
public:
    auto leastOpsExpressTarget(int x, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names/order
        ExpressionCostSolver solver(x);
        return solver.minimum_weight(target, 0) - 1;
    }
};
