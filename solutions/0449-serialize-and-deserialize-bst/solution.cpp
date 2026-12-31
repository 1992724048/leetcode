#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr char token_separator = ',';

auto parse_values(const std::string& data) -> std::vector<int> {
    std::vector<int> values;
    std::size_t start = 0;

    while (start < data.size()) {
        const std::size_t separator = data.find(token_separator, start);
        if (separator == std::string::npos) {
            values.push_back(std::stoi(data.substr(start)));
            break;
        }

        values.push_back(std::stoi(data.substr(start, separator - start)));
        start = separator + 1;
    }

    return values;
}

}  // namespace

class Codec {
public:
    auto serialize(TreeNode* root) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires non-static member functions
        if (root == nullptr) {
            return {};
        }

        std::string encoded;
        std::vector<TreeNode*> pending;
        pending.push_back(root);
        while (!pending.empty()) {
            TreeNode* node = pending.back();
            pending.pop_back();

            encoded += std::to_string(node->val);
            encoded += token_separator;

            if (node->right != nullptr) {
                pending.push_back(node->right);
            }
            if (node->left != nullptr) {
                pending.push_back(node->left);
            }
        }

        return encoded;
    }

    auto deserialize(std::string data) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires non-static member functions with a by-value parameter
        const std::vector<int> values = parse_values(data);
        if (values.empty()) {
            return nullptr;
        }

        auto* root = new TreeNode(values.front());
        std::vector<TreeNode*> pending;
        pending.push_back(root);

        for (std::size_t index = 1; index < values.size(); ++index) {
            const int value = values.at(index);
            auto* child = new TreeNode(value);
            if (value < pending.back()->val) {
                pending.back()->left = child;
            } else {
                TreeNode* parent = pending.back();
                while (!pending.empty() && pending.back()->val < value) {
                    parent = pending.back();
                    pending.pop_back();
                }
                parent->right = child;
            }

            pending.push_back(child);
        }

        return root;
    }
};
