#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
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

auto build_smallest_factors(const int limit) -> std::vector<int> {
    std::vector<int> smallest_factor(static_cast<std::size_t>(limit) + 1, 0);

    for (int value = 2; value <= limit; ++value) {
        if (smallest_factor[static_cast<std::size_t>(value)] != 0) {
            continue;
        }

        smallest_factor[static_cast<std::size_t>(value)] = value;
        if (static_cast<std::int64_t>(value) * value > limit) {
            continue;
        }

        for (int multiple = value * value; multiple <= limit; multiple += value) {
            if (smallest_factor[static_cast<std::size_t>(multiple)] == 0) {
                smallest_factor[static_cast<std::size_t>(multiple)] = value;
            }
        }
    }

    return smallest_factor;
}

}  // namespace

class Solution {
public:
    auto largestComponentSize(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int max_value = *std::ranges::max_element(nums);
        const std::vector<int> smallest_factor = build_smallest_factors(max_value);
        DisjointSet disjoint_set(nums.size());
        std::unordered_map<int, int> prime_owner;

        for (std::size_t index = 0; index < nums.size(); ++index) {
            const auto node = static_cast<int>(index);
            int remaining = nums[index];
            while (remaining > 1) {
                const int prime = smallest_factor[static_cast<std::size_t>(remaining)];
                const auto [owner, inserted] = prime_owner.emplace(prime, node);
                if (!inserted) {
                    disjoint_set.unite(owner->second, node);
                }

                while (remaining % prime == 0) {
                    remaining /= prime;
                }
            }
        }

        std::vector<int> component_sizes(nums.size(), 0);
        int largest_size = 0;
        for (std::size_t index = 0; index < nums.size(); ++index) {
            const auto root = static_cast<std::size_t>(disjoint_set.find(static_cast<int>(index)));
            ++component_sizes[root];
            largest_size = std::max(largest_size, component_sizes[root]);
        }

        return largest_size;
    }
};
