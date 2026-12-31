#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <queue>
#include <vector>

class Solution {
public:
    auto findMaximizedCapital(int project_limit, int initial_capital, std::vector<int>& profits, std::vector<int>& capital) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter,bugprone-easily-swappable-parameters): LeetCode template fixes the signature and parameter order
        const std::size_t project_count = profits.size();

        std::vector<std::size_t> order(project_count);
        std::iota(order.begin(), order.end(), std::size_t{0});
        std::ranges::sort(order, std::less<>{}, [&capital](const std::size_t index) -> int {
            return capital.at(index);
        });

        std::priority_queue<int> affordable_profits;
        std::int64_t wallet = initial_capital;
        std::size_t next_project = 0;

        for (int round = 0; round < project_limit; ++round) {
            while (next_project < project_count && capital.at(order.at(next_project)) <= wallet) {
                affordable_profits.push(profits.at(order.at(next_project)));
                ++next_project;
            }

            if (affordable_profits.empty()) {
                break;
            }

            wallet += affordable_profits.top();
            affordable_profits.pop();
        }

        return static_cast<int>(wallet);
    }
};
