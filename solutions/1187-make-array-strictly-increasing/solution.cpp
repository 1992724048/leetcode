#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto makeArrayIncreasing(std::vector<int>& arr1, std::vector<int>& arr2) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        std::vector<int> sorted_values(arr2.begin(), arr2.end());
        std::ranges::sort(sorted_values);
        const auto duplicates = std::ranges::unique(sorted_values);
        sorted_values.erase(duplicates.begin(), duplicates.end());

        const std::size_t value_count = sorted_values.size();
        const int impossible = static_cast<int>(arr1.size()) + 1;

        // costs[0]: arr1[index] stays unchanged; costs[k]: arr1[index] is replaced by sorted_values[k - 1].
        std::vector<int> costs(value_count + 1, impossible);
        costs[0] = 0;
        for (std::size_t k = 1; k <= value_count; ++k) {
            costs[k] = 1;
        }

        for (std::size_t index = 1; index < arr1.size(); ++index) {
            const int previous_unchanged = arr1[index - 1];
            const int current = arr1[index];

            std::vector<int> prefix_min(value_count + 1, impossible);
            for (std::size_t k = 1; k <= value_count; ++k) {
                prefix_min[k] = std::min(prefix_min[k - 1], costs[k]);
            }

            std::vector<int> next_costs(value_count + 1, impossible);

            const auto smaller_end = std::ranges::lower_bound(sorted_values, current);
            const auto smaller_count = static_cast<std::size_t>(smaller_end - sorted_values.begin());
            int keep_cost = prefix_min[smaller_count];
            if (previous_unchanged < current) {
                keep_cost = std::min(keep_cost, costs[0]);
            }
            next_costs[0] = keep_cost;

            for (std::size_t k = 1; k <= value_count; ++k) {
                int previous_cost = prefix_min[k - 1];
                if (previous_unchanged < sorted_values[k - 1]) {
                    previous_cost = std::min(previous_cost, costs[0]);
                }
                if (previous_cost < impossible) {
                    next_costs[k] = previous_cost + 1;
                }
            }

            costs = std::move(next_costs);
        }

        const int answer = *std::ranges::min_element(costs);
        return answer < impossible ? answer : -1;
    }
};
