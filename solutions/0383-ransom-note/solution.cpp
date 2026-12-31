#include <array>
#include <cstddef>
#include <string>

namespace {

constexpr std::size_t alphabet_size = 26;

}  // namespace

class Solution {
public:
    auto canConstruct(std::string ransomNote, std::string magazine) -> bool {  // NOLINT(performance-unnecessary-value-param, bugprone-easily-swappable-parameters, readability-convert-member-functions-to-static): LeetCode template fixes the signature and parameter names
        std::array<int, alphabet_size> remaining{};
        for (const char letter : magazine) {
            ++remaining.at(static_cast<std::size_t>(letter - 'a'));
        }

        for (const char letter : ransomNote) {
            const auto slot = static_cast<std::size_t>(letter - 'a');
            if (remaining.at(slot) == 0) {
                return false;
            }

            --remaining.at(slot);
        }

        return true;
    }
};
