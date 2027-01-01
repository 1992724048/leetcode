#include <cstddef>
#include <string>

class Solution {
public:
    auto isValid(std::string s) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template requires a non-static member function with a by-value parameter and a short name
        constexpr std::size_t kPatternLength = 3;
        std::string pending;
        pending.reserve(s.size());

        for (const char letter : s) {
            pending.push_back(letter);
            const std::size_t size = pending.size();
            if (size >= kPatternLength && pending[size - 3] == 'a' && pending[size - 2] == 'b' && pending[size - 1] == 'c') {
                pending.resize(size - kPatternLength);
            }
        }

        return pending.empty();
    }
};
