#include <unordered_map>
#include <vector>

class Solution {
public:
    auto isPossible(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<int, int> remaining;
        for (const int value : nums) {
            ++remaining[value];
        }

        std::unordered_map<int, int> tails;
        for (const int value : nums) {
            if (remaining[value] == 0) {
                continue;
            }

            const auto extendable = tails.find(value - 1);
            if (extendable != tails.end() && extendable->second > 0) {
                --extendable->second;
                ++tails[value];
                --remaining[value];
            } else if (remaining[value + 1] > 0 && remaining[value + 2] > 0) {
                --remaining[value];
                --remaining[value + 1];
                --remaining[value + 2];
                ++tails[value + 2];
            } else {
                return false;
            }
        }

        return true;
    }
};
