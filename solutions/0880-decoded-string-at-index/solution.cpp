#include <cstddef>
#include <string>

class Solution {
public:
    auto decodeAtIndex(std::string s, int k) -> std::string {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        long long decoded_length = 0;
        for (const char symbol : s) {
            if (symbol >= '1' && symbol <= '9') {
                decoded_length *= symbol - '0';
            } else {
                ++decoded_length;
            }
        }

        long long position = k;
        for (std::size_t index = s.size(); index-- > 0;) {
            const char symbol = s[index];
            if (symbol >= '1' && symbol <= '9') {
                decoded_length /= symbol - '0';
                if (decoded_length == 0) {
                    return {};
                }
                position = ((position - 1) % decoded_length) + 1;
                continue;
            }

            if (position == decoded_length) {
                return std::string{symbol};
            }
            --decoded_length;
        }

        return {};
    }
};
