#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxRotateFunction(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        const int count = static_cast<int>(nums.size());
        long long sum = 0;
        long long current = 0;

        for (int index = 0; index < count; ++index) {
            const int value = nums.at(static_cast<std::size_t>(index));
            sum += value;
            current += static_cast<long long>(value) * index;
        }

        long long best = current;
        for (int rotation = 1; rotation < count; ++rotation) {
            const int moved = nums.at(static_cast<std::size_t>(count - rotation));
            current += sum - (static_cast<long long>(moved) * count);
            best = std::max(best, current);
        }

        return static_cast<int>(best);
    }
};
