#include <cstddef>
#include <string>
#include <vector>

namespace {

auto is_similar(const std::string& left, const std::string& right) -> bool {
    int differences = 0;
    for (std::size_t index = 0; index < left.size(); ++index) {
        if (left[index] != right[index]) {
            ++differences;
            if (differences > 2) {
                return false;
            }
        }
    }

    return differences == 0 || differences == 2;
}

}  // namespace

class Solution {
public:
    auto numSimilarGroups(std::vector<std::string>& strs) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int count = static_cast<int>(strs.size());
        std::vector<int> parent(static_cast<std::size_t>(count));
        for (int node = 0; node < count; ++node) {
            parent[static_cast<std::size_t>(node)] = node;
        }

        auto find_root = [&parent](int node) -> int {
            int root = node;
            while (parent[root] != root) {
                root = parent[root];
            }

            int current = node;
            while (parent[current] != current) {
                const int next = parent[current];
                parent[current] = root;
                current = next;
            }

            return root;
        };

        int groups = count;
        for (int first = 0; first < count; ++first) {
            for (int second = first + 1; second < count; ++second) {
                if (!is_similar(strs[first], strs[second])) {
                    continue;
                }

                const int root_first = find_root(first);
                const int root_second = find_root(second);
                if (root_first != root_second) {
                    parent[root_first] = root_second;
                    --groups;
                }
            }
        }

        return groups;
    }
};
