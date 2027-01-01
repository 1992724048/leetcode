#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <unordered_set>
#include <vector>

namespace {

class DisjointSet {
public:
    explicit DisjointSet(const std::size_t count) : parent_(count), size_(count, 1) {
        for (std::size_t index = 0; index < count; ++index) {
            parent_[index] = static_cast<int>(index);
        }
    }

    auto find(const int node) -> int {
        int root = node;
        while (parent_[static_cast<std::size_t>(root)] != root) {
            root = parent_[static_cast<std::size_t>(root)];
        }

        int current = node;
        while (parent_[static_cast<std::size_t>(current)] != root) {
            const int next = parent_[static_cast<std::size_t>(current)];
            parent_[static_cast<std::size_t>(current)] = root;
            current = next;
        }

        return root;
    }

    auto unite(const int first, const int second) -> void {  // NOLINT(bugprone-easily-swappable-parameters): both arguments are node indices of the same kind and the merge is symmetric
        int first_root = find(first);
        int second_root = find(second);
        if (first_root == second_root) {
            return;
        }

        if (size_[static_cast<std::size_t>(first_root)] < size_[static_cast<std::size_t>(second_root)]) {
            std::swap(first_root, second_root);
        }

        parent_[static_cast<std::size_t>(second_root)] = first_root;
        size_[static_cast<std::size_t>(first_root)] += size_[static_cast<std::size_t>(second_root)];
    }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
};

}  // namespace

class Solution {
public:
    auto removeStones(std::vector<std::vector<int>>& stones) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int max_coordinate = 0;
        for (const std::vector<int>& stone : stones) {
            max_coordinate = std::max({max_coordinate, stone[0], stone[1]});
        }

        const int column_offset = max_coordinate + 1;
        DisjointSet disjoint_set(static_cast<std::size_t>(column_offset) * 2);
        for (const std::vector<int>& stone : stones) {
            disjoint_set.unite(stone[0], stone[1] + column_offset);
        }

        std::unordered_set<int> roots;
        for (const std::vector<int>& stone : stones) {
            roots.insert(disjoint_set.find(stone[0]));
        }

        return static_cast<int>(stones.size()) - static_cast<int>(roots.size());
    }
};
