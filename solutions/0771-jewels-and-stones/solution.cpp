#include <bitset>
#include <cstddef>
#include <string>

class Solution {
public:
    auto numJewelsInStones(std::string jewels, std::string stones) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with by-value parameters
        constexpr std::size_t character_count = 128;
        std::bitset<character_count> jewel_types;
        for (const char gem : jewels) {
            jewel_types.set(static_cast<std::size_t>(static_cast<unsigned char>(gem)));
        }

        int total = 0;
        for (const char stone : stones) {
            if (jewel_types.test(static_cast<std::size_t>(static_cast<unsigned char>(stone)))) {
                ++total;
            }
        }
        return total;
    }
};
