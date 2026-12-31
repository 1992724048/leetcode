#include <string>

class Solution {
public:
    auto findTheDifference(std::string s, std::string t) -> char {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with by-value parameters named s and t in this order
        unsigned int difference = 0;

        for (const char letter : s) {
            difference ^= static_cast<unsigned char>(letter);
        }

        for (const char letter : t) {
            difference ^= static_cast<unsigned char>(letter);
        }

        return static_cast<char>(difference);
    }
};
