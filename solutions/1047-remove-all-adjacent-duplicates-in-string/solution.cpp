#include <cstddef>
#include <string>

class Solution {
public:
    auto removeDuplicates(std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        std::size_t stack_size = 0;
        for (const char letter : s) {
            if (stack_size > 0 && s[stack_size - 1] == letter) {
                --stack_size;
            } else {
                s[stack_size] = letter;
                ++stack_size;
            }
        }

        s.resize(stack_size);
        return s;
    }
};
