#include <cstddef>
#include <numeric>
#include <vector>

namespace {

class DisjointSet {
public:
    explicit DisjointSet(const std::size_t count) : parent_(count), rank_(count, 0) {
        std::iota(parent_.begin(), parent_.end(), std::size_t{0});
    }

    auto find(const std::size_t node) -> std::size_t {
        std::size_t root = node;
        while (parent_[root] != root) {
            root = parent_[root];
        }

        std::size_t current = node;
        while (parent_[current] != root) {
            const std::size_t next = parent_[current];
            parent_[current] = root;
            current = next;
        }

        return root;
    }

    auto unite(const std::size_t first, const std::size_t second) -> bool {
        const std::size_t first_root = find(first);
        const std::size_t second_root = find(second);
        if (first_root == second_root) {
            return false;
        }

        if (rank_[first_root] < rank_[second_root]) {
            parent_[first_root] = second_root;
        } else if (rank_[first_root] > rank_[second_root]) {
            parent_[second_root] = first_root;
        } else {
            parent_[second_root] = first_root;
            ++rank_[first_root];
        }

        return true;
    }

private:
    std::vector<std::size_t> parent_;
    std::vector<int> rank_;
};

}  // namespace

class Solution {
public:
    auto findRedundantConnection(std::vector<std::vector<int>>& edges) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t node_count = edges.size();
        DisjointSet sets(node_count + 1);
        for (const std::vector<int>& edge : edges) {
            const auto first = static_cast<std::size_t>(edge[0]);
            const auto second = static_cast<std::size_t>(edge[1]);
            if (!sets.unite(first, second)) {
                return edge;
            }
        }

        return {};
    }
};
