#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <tuple>
#include <vector>

class Solution {
public:
    auto kSmallestPairs(std::vector<int>& nums1, std::vector<int>& nums2, int k) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        const auto pair_limit = static_cast<std::size_t>(k);
        using Candidate = std::tuple<std::int64_t, std::size_t, std::size_t>;

        std::priority_queue<Candidate, std::vector<Candidate>, std::greater<>> pending;
        const std::size_t initial_rows = std::min(pair_limit, nums1.size());
        for (std::size_t row = 0; row < initial_rows; ++row) {
            const auto sum = static_cast<std::int64_t>(nums1[row]) + nums2[0];
            pending.emplace(sum, row, 0);
        }

        std::vector<std::vector<int>> results;
        results.reserve(pair_limit);

        while (results.size() < pair_limit && !pending.empty()) {
            const Candidate best = pending.top();
            pending.pop();

            const std::size_t row = std::get<1>(best);
            const std::size_t column = std::get<2>(best);
            results.push_back({nums1[row], nums2[column]});

            const std::size_t next_column = column + 1;
            if (next_column < nums2.size()) {
                const auto sum = static_cast<std::int64_t>(nums1[row]) + nums2[next_column];
                pending.emplace(sum, row, next_column);
            }
        }

        return results;
    }
};
