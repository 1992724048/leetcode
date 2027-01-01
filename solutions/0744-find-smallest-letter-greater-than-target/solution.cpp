#include <algorithm>
#include <vector>

class Solution {
public:
    auto nextGreatestLetter(std::vector<char>& letters, char target) -> char {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto found = std::ranges::upper_bound(letters, target);
        if (found == letters.end()) {
            return letters.front();
        }

        return *found;
    }
};
