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

auto forms_tree_without(const std::vector<std::vector<int>>& edges, const std::size_t skipped_index) -> bool {
    DisjointSet sets(edges.size() + 1);
    for (std::size_t index = 0; index < edges.size(); ++index) {
        if (index == skipped_index) {
            continue;
        }

        const auto parent_node = static_cast<std::size_t>(edges[index][0]);
        const auto child_node = static_cast<std::size_t>(edges[index][1]);
        if (!sets.unite(parent_node, child_node)) {
            return false;
        }
    }

    return true;
}

}  // namespace

class Solution {
public:
    auto findRedundantDirectedConnection(std::vector<std::vector<int>>& edges) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t edge_count = edges.size();
        std::vector<int> incoming_edge(edge_count + 1, -1);
        std::size_t first_candidate = edge_count;
        std::size_t second_candidate = edge_count;
        for (std::size_t index = 0; index < edge_count; ++index) {
            const auto child = static_cast<std::size_t>(edges[index][1]);
            if (incoming_edge[child] == -1) {
                incoming_edge[child] = static_cast<int>(index);
            } else {
                first_candidate = static_cast<std::size_t>(incoming_edge[child]);
                second_candidate = index;
                break;
            }
        }

        if (second_candidate != edge_count) {
            if (forms_tree_without(edges, second_candidate)) {
                return edges[second_candidate];
            }
            return edges[first_candidate];
        }

        DisjointSet sets(edge_count + 1);
        for (const std::vector<int>& edge : edges) {
            const auto parent_node = static_cast<std::size_t>(edge[0]);
            const auto child_node = static_cast<std::size_t>(edge[1]);
            if (!sets.unite(parent_node, child_node)) {
                return edge;
            }
        }

        return {};
    }
};
