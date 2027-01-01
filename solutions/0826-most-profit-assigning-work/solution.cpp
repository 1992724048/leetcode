#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

class Solution {
public:
    auto maxProfitAssignment(std::vector<int>& difficulty, std::vector<int>& profit, std::vector<int>& worker) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        std::vector<std::pair<int, int>> jobs;
        jobs.reserve(difficulty.size());
        for (std::size_t index = 0; index < difficulty.size(); ++index) {
            jobs.emplace_back(difficulty[index], profit[index]);
        }
        std::ranges::sort(jobs);
        std::ranges::sort(worker);

        std::int64_t total = 0;
        std::size_t next_job = 0;
        int best_profit = 0;
        for (const int ability : worker) {
            while (next_job < jobs.size() && jobs[next_job].first <= ability) {
                best_profit = std::max(best_profit, jobs[next_job].second);
                ++next_job;
            }
            total += best_profit;
        }

        return static_cast<int>(total);
    }
};
