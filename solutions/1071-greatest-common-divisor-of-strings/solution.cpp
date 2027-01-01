#include <cstddef>
#include <numeric>
#include <string>

class Solution {
public:
    auto gcdOfStrings(std::string str1, std::string str2) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        if (str1 + str2 != str2 + str1) {
            return "";
        }

        const auto common_length = static_cast<std::size_t>(std::gcd(str1.size(), str2.size()));
        return str1.substr(0, common_length);
    }
};
