#include <bit>

class Solution {
public:
    auto kthGrammar([[maybe_unused]] int n, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the non-static member signature, parameter order and short parameter names
        return std::popcount(static_cast<unsigned int>(k - 1)) % 2;
    }
};
