#include <cstddef>
#include <utility>
#include <vector>

namespace {

class RangeTreeBuilder {
public:
    explicit RangeTreeBuilder(const int max_value)
        : max_value_(max_value),
          stride_(max_value + 2),
          catalan_(compute_catalan(max_value)),
          memo_(static_cast<std::size_t>(stride_) * static_cast<std::size_t>(stride_)) {}

    auto generate() -> std::vector<TreeNode*> {
        if (max_value_ < 1) {
            return {nullptr};
        }

        return std::move(build_range(1, max_value_));
    }

private:
    struct RangeEntry {
        bool ready = false;
        std::vector<TreeNode*> trees;
    };

    static auto compute_catalan(const int max_value) -> std::vector<std::size_t> {
        const int count_size = max_value < 1 ? 1 : max_value + 1;
        std::vector<std::size_t> counts(static_cast<std::size_t>(count_size), 0);
        counts[0] = 1;
        for (int size = 1; size <= max_value; ++size) {
            for (int left_size = 0; left_size < size; ++left_size) {
                const int right_size = size - 1 - left_size;
                counts[static_cast<std::size_t>(size)] +=
                    counts[static_cast<std::size_t>(left_size)] * counts[static_cast<std::size_t>(right_size)];
            }
        }

        return counts;
    }

    auto build_range(const int low, const int high) -> std::vector<TreeNode*>& {
        if (low > high) {
            return empty_range_;
        }

        const std::size_t index = (static_cast<std::size_t>(low) * static_cast<std::size_t>(stride_)) +
                                  static_cast<std::size_t>(high);
        RangeEntry& entry = memo_[index];
        if (entry.ready) {
            return entry.trees;
        }

        const int size = high - low + 1;
        entry.trees.reserve(catalan_[static_cast<std::size_t>(size)]);

        for (int root_value = low; root_value <= high; ++root_value) {
            const std::vector<TreeNode*>& left_trees = build_range(low, root_value - 1);
            const std::vector<TreeNode*>& right_trees = build_range(root_value + 1, high);

            for (TreeNode* left_child : left_trees) {
                for (TreeNode* right_child : right_trees) {
                    entry.trees.push_back(new TreeNode{root_value, left_child, right_child});
                }
            }
        }

        entry.ready = true;
        return entry.trees;
    }

    int max_value_;
    int stride_;
    std::vector<std::size_t> catalan_;
    std::vector<RangeEntry> memo_;
    std::vector<TreeNode*> empty_range_{nullptr};
};

}  // namespace

class Solution {
public:
    auto generateTrees(int n) -> std::vector<TreeNode*> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return RangeTreeBuilder{n}.generate();
    }
};
