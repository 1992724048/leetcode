#include <cstddef>
#include <string>

class Solution {
public:
    auto strWithout3a3b(int a_count, int b_count) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::string result;
        result.reserve(static_cast<std::size_t>(a_count) + static_cast<std::size_t>(b_count));

        while (a_count > 0 || b_count > 0) {
            const std::size_t length = result.size();
            const bool tail_two_a = length >= 2 && result[length - 1] == 'a' && result[length - 2] == 'a';
            const bool tail_two_b = length >= 2 && result[length - 1] == 'b' && result[length - 2] == 'b';

            bool take_a = a_count > b_count;
            if (a_count == 0) {
                take_a = false;
            }
            if (b_count == 0) {
                take_a = true;
            }
            if (tail_two_a) {
                take_a = false;
            }
            if (tail_two_b) {
                take_a = true;
            }

            if (take_a) {
                result.push_back('a');
                --a_count;
            } else {
                result.push_back('b');
                --b_count;
            }
        }

        return result;
    }
};
