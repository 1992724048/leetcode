#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class Solution {
public:
    auto numDistinct(std::string source, std::string target) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these by-value parameters in this order
        const std::size_t target_size = target.size();
        std::vector<std::uint64_t> ways(target_size + 1, 0);
        ways.at(0) = 1;

        for (const char letter : source) {
            for (std::size_t length = target_size; length >= 1; --length) {
                if (letter == target.at(length - 1)) {
                    ways.at(length) += ways.at(length - 1);
                }
            }
        }

        return static_cast<int>(ways.at(target_size));
    }
};
