#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto candy(std::vector<int>& ratings) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = ratings.size();
        std::vector<int> given(count, 1);

        for (std::size_t index = 1; index < count; ++index) {
            if (ratings[index] > ratings[index - 1]) {
                given[index] = given[index - 1] + 1;
            }
        }

        for (std::size_t index = count - 1; index > 0; --index) {
            if (ratings[index - 1] > ratings[index]) {
                given[index - 1] = std::max(given[index - 1], given[index] + 1);
            }
        }

        int total = 0;
        for (const int amount : given) {
            total += amount;
        }

        return total;
    }
};
