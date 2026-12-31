#include <cstdint>
#include <string>
#include <vector>

namespace {

enum class FrameStage : std::uint8_t { Enter, AfterLeft, AfterRight };

struct Frame {
    TreeNode* node;
    FrameStage stage;
};

}  // namespace

class Solution {
public:
    auto tree2str(TreeNode* root) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::string output;
        if (root == nullptr) {
            return output;
        }

        std::vector<Frame> stack;
        stack.push_back(Frame{.node = root, .stage = FrameStage::Enter});

        while (!stack.empty()) {
            TreeNode* node = stack.back().node;
            const FrameStage stage = stack.back().stage;

            if (stage == FrameStage::Enter) {
                output += std::to_string(node->val);
                if (node->left != nullptr) {
                    output.push_back('(');
                    stack.back().stage = FrameStage::AfterLeft;
                    stack.push_back(Frame{.node = node->left, .stage = FrameStage::Enter});
                } else if (node->right != nullptr) {
                    output += "()(";
                    stack.back().stage = FrameStage::AfterRight;
                    stack.push_back(Frame{.node = node->right, .stage = FrameStage::Enter});
                } else {
                    stack.pop_back();
                }
            } else if (stage == FrameStage::AfterLeft) {
                output.push_back(')');
                if (node->right != nullptr) {
                    output.push_back('(');
                    stack.back().stage = FrameStage::AfterRight;
                    stack.push_back(Frame{.node = node->right, .stage = FrameStage::Enter});
                } else {
                    stack.pop_back();
                }
            } else {
                output.push_back(')');
                stack.pop_back();
            }
        }

        return output;
    }
};
