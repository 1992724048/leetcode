#include <cstddef>
#include <vector>

class Solution {
public:
    auto dailyTemperatures(std::vector<int>& temperatures) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t day_count = temperatures.size();
        std::vector<int> waits(day_count, 0);
        std::vector<std::size_t> candidates;
        candidates.reserve(day_count);

        for (std::size_t day = 0; day < day_count; ++day) {
            while (!candidates.empty() && temperatures[candidates.back()] < temperatures[day]) {
                const std::size_t earlier = candidates.back();
                candidates.pop_back();
                waits[earlier] = static_cast<int>(day - earlier);
            }
            candidates.push_back(day);
        }

        return waits;
    }
};
