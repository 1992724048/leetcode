class Solution {
public:
    auto lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        if (root == nullptr || root == p || root == q) {
            return root;
        }

        SearchContext context{.node_p = p, .node_q = q, .lca_node = nullptr, .single_node = nullptr};
        const int total = search(root, context);
        return total == 1 ? context.single_node : context.lca_node;
    }

private:
    struct SearchContext {
        TreeNode* node_p;
        TreeNode* node_q;
        TreeNode* lca_node;
        TreeNode* single_node;
    };

    static auto prefetch_node([[maybe_unused]] const TreeNode* node) -> void {
#if defined(__GNUC__) || defined(__clang__)
        __builtin_prefetch(node);
#endif
    }

    static auto search(TreeNode* node, SearchContext& context) -> int {
        while (node != context.node_p && node != context.node_q) {
            TreeNode* left_child = node->left;
            TreeNode* right_child = node->right;
            if (left_child != nullptr && right_child != nullptr) {
                break;
            }

            if (left_child == nullptr) {
                if (right_child == nullptr) {
                    return 0;
                }

                node = right_child;
            } else {
                node = left_child;
            }
        }

        if (node == context.node_p || node == context.node_q) {
            context.single_node = node;
            return 1;
        }

        prefetch_node(node->right);
        const int left_count = search(node->left, context);
        if (left_count == 2) {
            return 2;
        }

        const int right_count = search(node->right, context);
        if (right_count == 2) {
            return 2;
        }

        const int total = left_count + right_count;
        if (total == 2) {
            context.lca_node = node;
            return 2;
        }

        return total;
    }
};
