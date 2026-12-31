#include <cstddef>
#include <string>

class Solution {
public:
    auto isValidSerialization(std::string preorder) -> bool {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        int slots = 1;
        std::size_t start = 0;

        while (start <= preorder.size()) {
            const std::size_t comma = preorder.find(',', start);
            const std::size_t end = (comma == std::string::npos) ? preorder.size() : comma;
            if (slots == 0) {
                return false;
            }

            --slots;
            const bool is_null_node = (end - start == 1) && (preorder[start] == '#');
            if (!is_null_node) {
                slots += 2;
            }

            if (comma == std::string::npos) {
                break;
            }

            start = comma + 1;
        }

        return slots == 0;
    }
};
