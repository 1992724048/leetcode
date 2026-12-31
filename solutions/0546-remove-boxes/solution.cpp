#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

class BoxRemover {
public:
    explicit BoxRemover(const std::vector<int>& boxes)
        : boxes_(&boxes),
          size_(boxes.size()),
          memo_(boxes.size() * boxes.size() * (boxes.size() + 1), uncomputed) {}

    auto max_points() -> int {
        return solve(0, static_cast<int>(size_) - 1, 0);
    }

private:
    auto solve(int left, int right, int extra) -> int {
        if (left > right) {
            return 0;
        }

        const std::size_t memo_index = state_index(left, right, extra);
        if (memo_.at(memo_index) != uncomputed) {
            return memo_.at(memo_index);
        }

        int group_left = left;
        int group_extra = extra;
        while (group_left + 1 <= right && boxes_->at(static_cast<std::size_t>(group_left) + 1) == boxes_->at(static_cast<std::size_t>(group_left))) {
            ++group_left;
            ++group_extra;
        }

        const int group_size = group_extra + 1;
        int best = (group_size * group_size) + solve(group_left + 1, right, 0);
        const int group_color = boxes_->at(static_cast<std::size_t>(group_left));
        for (int split = group_left + 1; split <= right; ++split) {
            if (boxes_->at(static_cast<std::size_t>(split)) == group_color) {
                const int merged = solve(split, right, group_extra + 1);
                const int candidate = solve(group_left + 1, split - 1, 0) + merged;
                best = std::max(best, candidate);
            }
        }

        memo_.at(memo_index) = best;

        return best;
    }

    [[nodiscard]] auto state_index(int left, int right, int extra) const -> std::size_t {  // NOLINT(bugprone-easily-swappable-parameters): private helper whose three indices are always passed positionally as left, right, extra
        const auto row = static_cast<std::size_t>(left);
        const auto column = static_cast<std::size_t>(right);
        const auto depth = static_cast<std::size_t>(extra);
        const std::size_t layer_size = size_ + 1;

        return (((row * size_) + column) * layer_size) + depth;
    }

    static constexpr int uncomputed = -1;

    const std::vector<int>* boxes_;
    std::size_t size_;
    std::vector<int> memo_;
};

}  // namespace

class Solution {
public:
    auto removeBoxes(std::vector<int>& boxes) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        BoxRemover remover(boxes);

        return remover.max_points();
    }
};
