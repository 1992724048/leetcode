#include <cctype>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr int decimal_base = 10;

struct Frame {
    int depth;
    TreeNode* node;
};

}  // namespace

class Solution {
public:
    auto recoverFromPreorder(std::string traversal) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        std::vector<Frame> path;
        TreeNode* root = nullptr;
        std::size_t pos = 0;
        while (pos < traversal.size()) {
            int depth = 0;
            while (pos < traversal.size() && traversal[pos] == '-') {
                ++depth;
                ++pos;
            }

            int value = 0;
            while (pos < traversal.size() && std::isdigit(static_cast<unsigned char>(traversal[pos])) != 0) {
                value = (value * decimal_base) + (traversal[pos] - '0');
                ++pos;
            }

            while (!path.empty() && path.back().depth >= depth) {
                path.pop_back();
            }

            auto* node = new TreeNode(value);
            if (path.empty()) {
                root = node;
            } else if (path.back().node->left == nullptr) {
                path.back().node->left = node;
            } else {
                path.back().node->right = node;
            }

            path.push_back(Frame{.depth = depth, .node = node});
        }

        return root;
    }
};
