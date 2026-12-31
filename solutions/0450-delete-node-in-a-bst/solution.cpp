class Solution {
public:
    auto deleteNode(TreeNode* root, int key) -> TreeNode* {
        if (root == nullptr) {
            return nullptr;
        }

        if (key < root->val) {
            root->left = deleteNode(root->left, key);
        } else if (key > root->val) {
            root->right = deleteNode(root->right, key);
        } else {
            if (root->left == nullptr) {
                TreeNode* replacement = root->right;
                delete root;
                return replacement;
            }
            if (root->right == nullptr) {
                TreeNode* replacement = root->left;
                delete root;
                return replacement;
            }

            TreeNode* successor = root->right;
            while (successor->left != nullptr) {
                successor = successor->left;
            }

            root->val = successor->val;
            root->right = deleteNode(root->right, successor->val);
        }

        return root;
    }
};
