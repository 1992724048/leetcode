#include <cstddef>
#include <vector>

class Solution {
public:
    auto isOneBitCharacter(std::vector<int>& bits) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t position = 0;
        while (position + 1 < bits.size()) {
            position += bits[position] == 1 ? 2 : 1;
        }

        return position == bits.size() - 1;
    }
};
