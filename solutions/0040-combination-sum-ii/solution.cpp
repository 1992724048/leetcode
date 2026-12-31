#include <algorithm>
#include <cstddef>
#include <span>
#include <vector>

namespace {

auto search_combinations(std::span<const int> candidates, int remaining, std::vector<int>& current, std::vector<std::vector<int>>& results) -> void {
    if (remaining == 0) {
        results.push_back(current);
        return;
    }

    for (std::size_t index = 0; index < candidates.size(); ++index) {
        const int candidate = candidates[index];
        if (candidate > remaining) {
            break;
        }

        if (index > 0 && candidate == candidates[index - 1]) {
            continue;
        }

        current.push_back(candidate);
        search_combinations(candidates.subspan(index + 1), remaining - candidate, current, results);
        current.pop_back();
    }
}

}  // namespace

class Solution {
public:
    auto combinationSum2(std::vector<int>& candidates, int target) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(candidates);

        std::vector<std::vector<int>> results;
        std::vector<int> current;
        search_combinations(candidates, target, current, results);

        return results;
    }
};
