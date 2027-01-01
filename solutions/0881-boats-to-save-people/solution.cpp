#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto numRescueBoats(std::vector<int>& people, int limit) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        std::ranges::sort(people);

        std::size_t lightest = 0;
        std::size_t heaviest = people.size() - 1;
        int boats = 0;

        while (lightest <= heaviest) {
            if (lightest == heaviest) {
                ++boats;
                break;
            }

            if (people[lightest] + people[heaviest] <= limit) {
                ++lightest;
            }

            --heaviest;
            ++boats;
        }

        return boats;
    }
};
