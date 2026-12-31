#include <limits>
#include <vector>

class Solution {
public:
    auto increasingTriplet(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int smallest = std::numeric_limits<int>::max();
        int second_smallest = std::numeric_limits<int>::max();

        for (const int value : nums) {
            if (value <= smallest) {
                smallest = value;
            } else if (value <= second_smallest) {
                second_smallest = value;
            } else {
                return true;
            }
        }

        return false;
    }
};
