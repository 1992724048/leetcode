#include <cstddef>
#include <vector>

class Solution {
public:
    auto validMountainArray(std::vector<int>& arr) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::size_t min_mountain_length = 3;
        const std::size_t length = arr.size();
        if (length < min_mountain_length) {
            return false;
        }

        std::size_t peak = 0;
        while (peak + 1 < length && arr[peak] < arr[peak + 1]) {
            ++peak;
        }

        if (peak == 0 || peak + 1 == length) {
            return false;
        }

        while (peak + 1 < length && arr[peak] > arr[peak + 1]) {
            ++peak;
        }

        return peak + 1 == length;
    }
};
