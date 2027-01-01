class Solution {
public:
    auto findInMountainArray(int target, MountainArray& mountain_arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int length = mountain_arr.length();

        int low = 0;
        int high = length - 1;
        while (low < high) {
            const int middle = low + ((high - low) / 2);
            if (mountain_arr.get(middle) < mountain_arr.get(middle + 1)) {
                low = middle + 1;
            } else {
                high = middle;
            }
        }
        const int peak = low;

        low = 0;
        high = peak;
        while (low < high) {
            const int middle = low + ((high - low) / 2);
            if (mountain_arr.get(middle) < target) {
                low = middle + 1;
            } else {
                high = middle;
            }
        }
        if (mountain_arr.get(low) == target) {
            return low;
        }

        low = peak;
        high = length - 1;
        while (low < high) {
            const int middle = low + ((high - low) / 2);
            if (mountain_arr.get(middle) > target) {
                low = middle + 1;
            } else {
                high = middle;
            }
        }
        if (mountain_arr.get(low) == target) {
            return low;
        }

        return -1;
    }
};
