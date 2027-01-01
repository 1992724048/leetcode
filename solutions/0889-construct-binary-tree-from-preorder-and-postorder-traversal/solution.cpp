#include <cstddef>
#include <unordered_map>
#include <vector>

namespace {

struct BuildRange {
    int pre_begin;
    int pre_end;
    int post_begin;
    int post_end;
};

auto build_subtree(const std::vector<int>& preorder, const BuildRange& range,
                   const std::unordered_map<int, int>& post_index) -> TreeNode* {
    if (range.pre_begin >= range.pre_end) {
        return nullptr;
    }

    auto* root = new TreeNode(preorder[static_cast<std::size_t>(range.pre_begin)]);
    if (range.pre_end - range.pre_begin == 1) {
        return root;
    }

    const std::size_t left_root_index = static_cast<std::size_t>(range.pre_begin) + 1;
    const int left_root_value = preorder[left_root_index];
    const int left_root_post = post_index.at(left_root_value);
    const int left_size = left_root_post - range.post_begin + 1;

    root->left = build_subtree(preorder,
                               BuildRange{.pre_begin = range.pre_begin + 1,
                                          .pre_end = range.pre_begin + 1 + left_size,
                                          .post_begin = range.post_begin,
                                          .post_end = range.post_begin + left_size,},
                               post_index);
    root->right = build_subtree(preorder,
                                BuildRange{.pre_begin = range.pre_begin + 1 + left_size,
                                           .pre_end = range.pre_end,
                                           .post_begin = range.post_begin + left_size,
                                           .post_end = range.post_end - 1,},
                                post_index);
    return root;
}

}  // namespace

class Solution {
public:
    auto constructFromPrePost(std::vector<int>& preorder, std::vector<int>& postorder) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        std::unordered_map<int, int> post_index;
        for (std::size_t i = 0; i < postorder.size(); ++i) {
            post_index[postorder[i]] = static_cast<int>(i);
        }

        const BuildRange full_range{.pre_begin = 0,
                                    .pre_end = static_cast<int>(preorder.size()),
                                    .post_begin = 0,
                                    .post_end = static_cast<int>(postorder.size()),};
        return build_subtree(preorder, full_range, post_index);
    }
};
