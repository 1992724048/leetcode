#include <algorithm>
#include <cstddef>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

class DisjointSet {
public:
    explicit DisjointSet(std::size_t element_count) : parents_(element_count) {
        std::iota(parents_.begin(), parents_.end(), 0);
    }

    auto find(std::size_t node) -> std::size_t {
        while (parents_[node] != node) {
            parents_[node] = parents_[parents_[node]];
            node = parents_[node];
        }

        return node;
    }

    void unite(std::size_t first, std::size_t second) {
        const std::size_t first_root = find(first);
        const std::size_t second_root = find(second);
        if (first_root != second_root) {
            parents_[first_root] = second_root;
        }
    }

private:
    std::vector<std::size_t> parents_;
};

}  // namespace

class Solution {
public:
    auto accountsMerge(std::vector<std::vector<std::string>>& accounts) -> std::vector<std::vector<std::string>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        DisjointSet groups(accounts.size());
        std::unordered_map<std::string, std::size_t> first_owner;
        for (std::size_t account = 0; account < accounts.size(); ++account) {
            for (std::size_t position = 1; position < accounts[account].size(); ++position) {
                const auto [owner, inserted] = first_owner.emplace(accounts[account][position], account);
                if (!inserted) {
                    groups.unite(account, owner->second);
                }
            }
        }

        std::vector<std::vector<std::string>> buckets(accounts.size());
        for (std::size_t account = 0; account < accounts.size(); ++account) {
            std::vector<std::string>& bucket = buckets[groups.find(account)];
            for (std::size_t position = 1; position < accounts[account].size(); ++position) {
                bucket.push_back(accounts[account][position]);
            }
        }

        std::vector<std::vector<std::string>> merged;
        for (std::size_t root = 0; root < accounts.size(); ++root) {
            std::vector<std::string>& bucket = buckets[root];
            if (bucket.empty()) {
                continue;
            }

            std::ranges::sort(bucket);
            bucket.erase(std::ranges::unique(bucket).begin(), bucket.end());

            std::vector<std::string> entry;
            entry.reserve(bucket.size() + 1);
            entry.push_back(accounts[root][0]);
            entry.insert(entry.end(), bucket.begin(), bucket.end());
            merged.push_back(std::move(entry));
        }

        std::ranges::sort(merged);
        return merged;
    }
};
