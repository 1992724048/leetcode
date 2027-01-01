#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto shipWithinDays(std::vector<int>& weights, int days) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int low = 0;
        int high = 0;
        for (const int weight : weights) {
            low = std::max(low, weight);
            high += weight;
        }

        while (low < high) {
            const int capacity = low + ((high - low) / 2);
            if (is_feasible(weights, capacity, days)) {
                high = capacity;
            } else {
                low = capacity + 1;
            }
        }

        return low;
    }

private:
    static auto is_feasible(const std::vector<int>& weights, int capacity, int days) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): internal helper takes capacity then the day limit in reading order
        int required_days = 1;
        int current_load = 0;

        for (const int weight : weights) {
            if (current_load + weight > capacity) {
                ++required_days;
                current_load = 0;
            }
            current_load += weight;
        }

        return required_days <= days;
    }
};
