/**
 * Forward declaration of guess API.
 * @param  num   your guess
 * @return 	     -1 if num is higher than the picked number
 *			      1 if num is lower than the picked number
 *               otherwise return 0
 * int guess(int num);
 */

class Solution {
public:
    auto guessNumber(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int low = 1;
        int high = n;

        while (low <= high) {
            const int middle = low + ((high - low) / 2);
            const int outcome = guess(middle);
            if (outcome == 0) {
                return middle;
            }

            if (outcome < 0) {
                high = middle - 1;
            } else {
                low = middle + 1;
            }
        }

        return low;
    }
};
