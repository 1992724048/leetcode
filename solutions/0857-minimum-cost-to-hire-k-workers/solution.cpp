#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <queue>
#include <vector>

class Solution {
public:
    auto mincostToHireWorkers(std::vector<int>& quality, std::vector<int>& wage, int group_size) -> double {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and parameter name k
        const std::size_t count = quality.size();
        std::vector<std::size_t> order(count);
        std::iota(order.begin(), order.end(), std::size_t{0});
        std::ranges::sort(order, [&quality, &wage](std::size_t left, std::size_t right) -> bool {
            const long long left_product = static_cast<long long>(wage[left]) * quality[right];
            const long long right_product = static_cast<long long>(wage[right]) * quality[left];
            return left_product < right_product;
        });

        std::priority_queue<int> selected;
        long long total_quality = 0;
        double best = std::numeric_limits<double>::infinity();
        for (const std::size_t index : order) {
            selected.push(quality[index]);
            total_quality += quality[index];
            if (selected.size() > static_cast<std::size_t>(group_size)) {
                total_quality -= selected.top();
                selected.pop();
            }

            if (selected.size() == static_cast<std::size_t>(group_size)) {
                const double cost = static_cast<double>(wage[index]) / static_cast<double>(quality[index]) * static_cast<double>(total_quality);
                best = std::min(best, cost);
            }
        }

        return best;
    }
};
