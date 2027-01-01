#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto customSortString(std::string order, std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature, by-value parameters and parameter names
        constexpr std::size_t alphabet_size = 26;

        std::array<std::size_t, alphabet_size> counts{};
        for (const char letter : s) {
            ++counts.at(static_cast<std::size_t>(letter - 'a'));
        }

        std::string result;
        result.reserve(s.size());
        for (const char letter : order) {
            const auto slot = static_cast<std::size_t>(letter - 'a');
            result.append(counts.at(slot), letter);
            counts.at(slot) = 0;
        }

        for (std::size_t slot = 0; slot < alphabet_size; ++slot) {
            result.append(counts.at(slot), static_cast<char>('a' + static_cast<int>(slot)));
        }

        return result;
    }
};
