#include <array>
#include <cstddef>
#include <string>

namespace {

constexpr std::size_t alphabet_size = 26;

}  // namespace

class Solution {
public:
    auto firstUniqChar(std::string s) -> int {  // NOLINT(performance-unnecessary-value-param, readability-identifier-length, readability-convert-member-functions-to-static): LeetCode template fixes the by-value parameter, its name and the non-static member signature
        std::array<int, alphabet_size> occurrences{};
        for (const char letter : s) {
            ++occurrences.at(static_cast<std::size_t>(letter - 'a'));
        }

        for (std::size_t index = 0; index < s.size(); ++index) {
            if (occurrences.at(static_cast<std::size_t>(s[index] - 'a')) == 1) {
                return static_cast<int>(index);
            }
        }

        return -1;
    }
};
