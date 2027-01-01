#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;

}  // namespace

class Solution {
public:
    auto smallestEquivalentString(std::string s1, std::string s2, std::string baseStr) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names/order
        std::vector<std::size_t> parent(alphabet_size);
        for (std::size_t index = 0; index < parent.size(); ++index) {
            parent[index] = index;
        }

        for (std::size_t index = 0; index < s1.size(); ++index) {
            const std::size_t root_a = find_root(parent, static_cast<std::size_t>(s1[index] - 'a'));
            const std::size_t root_b = find_root(parent, static_cast<std::size_t>(s2[index] - 'a'));
            if (root_a == root_b) {
                continue;
            }

            parent[std::max(root_a, root_b)] = std::min(root_a, root_b);
        }

        for (char& letter : baseStr) {
            const std::size_t root = find_root(parent, static_cast<std::size_t>(letter - 'a'));
            letter = static_cast<char>('a' + root);
        }

        return baseStr;
    }

private:
    static auto find_root(std::vector<std::size_t>& parent, std::size_t node) -> std::size_t {
        while (parent[node] != node) {
            parent[node] = parent[parent[node]];
            node = parent[node];
        }

        return node;
    }
};
