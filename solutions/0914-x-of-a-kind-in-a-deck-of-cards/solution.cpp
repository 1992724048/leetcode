#include <cstddef>
#include <numeric>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto hasGroupsSizeX(std::vector<int>& deck) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<int, int> counts;
        counts.reserve(deck.size());
        for (const int card : deck) {
            ++counts[card];
        }

        int common_divisor = 0;
        for (const auto& entry : counts) {
            common_divisor = std::gcd(common_divisor, entry.second);
        }

        return common_divisor >= 2;
    }
};
