#include <cstddef>
#include <string>

class Solution {
public:
    auto defangIPaddr(std::string address) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::size_t added_characters = 6;
        std::string result;
        result.reserve(address.size() + added_characters);
        for (const char symbol : address) {
            if (symbol == '.') {
                result += "[.]";
            } else {
                result.push_back(symbol);
            }
        }

        return result;
    }
};
