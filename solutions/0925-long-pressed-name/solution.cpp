#include <cstddef>
#include <string>

class Solution {
public:
    auto isLongPressedName(std::string name, std::string typed) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        std::size_t name_pos = 0;

        for (std::size_t typed_pos = 0; typed_pos < typed.size(); ++typed_pos) {
            if (name_pos < name.size() && typed[typed_pos] == name[name_pos]) {
                ++name_pos;
            } else if (typed_pos == 0 || typed[typed_pos] != typed[typed_pos - 1]) {
                return false;
            }
        }

        return name_pos == name.size();
    }
};
