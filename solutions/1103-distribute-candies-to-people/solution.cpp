#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto distributeCandies(int candies, int num_people) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        std::vector<int> distribution(static_cast<std::size_t>(num_people), 0);
        long long remaining = candies;
        long long gift = 1;
        std::size_t person = 0;
        while (remaining > 0) {
            const long long given = std::min(remaining, gift);
            distribution[person] += static_cast<int>(given);
            remaining -= given;
            ++gift;
            person = (person + 1) % distribution.size();
        }

        return distribution;
    }
};
