#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr char token_separator = ',';
constexpr char null_marker = '#';

struct PendingSlot {
    TreeNode* node;
    bool left_filled;
};

auto split_tokens(const std::string& data) -> std::vector<std::string> {
    std::vector<std::string> tokens;
    std::size_t start = 0;

    while (start < data.size()) {
        const std::size_t separator = data.find(token_separator, start);
        if (separator == std::string::npos) {
            tokens.push_back(data.substr(start));
            break;
        }

        tokens.push_back(data.substr(start, separator - start));
        start = separator + 1;
    }

    return tokens;
}

auto parse_node(const std::string& token) -> TreeNode* {
    if (token.front() == null_marker) {
        return nullptr;
    }

    return new TreeNode(std::stoi(token));
}

}  // namespace

class Codec {
public:
    auto serialize(TreeNode* root) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires non-static member functions
        std::string encoded;
        std::vector<TreeNode*> pending;
        pending.push_back(root);

        while (!pending.empty()) {
            TreeNode* node = pending.back();
            pending.pop_back();

            if (node == nullptr) {
                encoded += null_marker;
                encoded += token_separator;
                continue;
            }

            encoded += std::to_string(node->val);
            encoded += token_separator;
            pending.push_back(node->right);
            pending.push_back(node->left);
        }

        return encoded;
    }

    auto deserialize(std::string data) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires non-static member functions with a by-value parameter
        const std::vector<std::string> tokens = split_tokens(data);
        if (tokens.empty() || tokens.front().front() == null_marker) {
            return nullptr;
        }

        TreeNode* root = parse_node(tokens.front());
        std::vector<PendingSlot> pending;
        pending.push_back(PendingSlot{.node = root, .left_filled = false});

        for (std::size_t index = 1; index < tokens.size() && !pending.empty(); ++index) {
            TreeNode* child = parse_node(tokens[index]);
            TreeNode* parent = pending.back().node;
            if (!pending.back().left_filled) {
                parent->left = child;
                pending.back().left_filled = true;
            } else {
                parent->right = child;
                pending.pop_back();
            }

            if (child != nullptr) {
                pending.push_back(PendingSlot{.node = child, .left_filled = false});
            }
        }

        return root;
    }
};
