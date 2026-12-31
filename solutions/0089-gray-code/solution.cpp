#include <cstddef>
#include <vector>

class Solution {
public:
    auto grayCode(int n) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const int count = 1 << n;
        std::vector<int> sequence;
        sequence.reserve(static_cast<std::size_t>(count));

        for (int index = 0; index < count; ++index) {
            sequence.push_back(index ^ (index >> 1));
        }

        return sequence;
    }
};
