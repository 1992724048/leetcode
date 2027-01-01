#include <algorithm>
#include <cstddef>
#include <tuple>
#include <vector>

class Solution {
public:
    auto verticalTraversal(TreeNode* root) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        struct NodeRecord {
            int column;
            int row;
            int value;
        };

        std::vector<NodeRecord> records;
        std::vector<std::tuple<TreeNode*, int, int>> pending;
        pending.emplace_back(root, 0, 0);

        while (!pending.empty()) {
            const auto [node, column, row] = pending.back();
            pending.pop_back();

            records.push_back(NodeRecord{.column = column, .row = row, .value = node->val});
            if (node->left != nullptr) {
                pending.emplace_back(node->left, column - 1, row + 1);
            }
            if (node->right != nullptr) {
                pending.emplace_back(node->right, column + 1, row + 1);
            }
        }

        std::ranges::sort(records, [](const NodeRecord& lhs, const NodeRecord& rhs) -> bool {
            if (lhs.column != rhs.column) {
                return lhs.column < rhs.column;
            }
            if (lhs.row != rhs.row) {
                return lhs.row < rhs.row;
            }
            return lhs.value < rhs.value;
        });

        std::vector<std::vector<int>> traversal;
        int active_column = 0;
        for (const NodeRecord& record : records) {
            if (traversal.empty() || record.column != active_column) {
                traversal.emplace_back();
                active_column = record.column;
            }
            traversal.back().push_back(record.value);
        }

        return traversal;
    }
};
