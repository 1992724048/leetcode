#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto checkInclusion(std::string s1, std::string s2) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function, parameter names s1 and s2 and by-value string parameters
        constexpr std::size_t alphabet_size = 26;
        constexpr char first_letter = 'a';

        if (s1.size() > s2.size()) {
            return false;
        }

        std::array<int, alphabet_size> target{};
        std::array<int, alphabet_size> window{};
        for (const char letter : s1) {
            ++target.at(static_cast<std::size_t>(letter - first_letter));
        }
        for (std::size_t index = 0; index < s1.size(); ++index) {
            ++window.at(static_cast<std::size_t>(s2.at(index) - first_letter));
        }

        if (window == target) {
            return true;
        }

        for (std::size_t right = s1.size(); right < s2.size(); ++right) {
            ++window.at(static_cast<std::size_t>(s2.at(right) - first_letter));
            --window.at(static_cast<std::size_t>(s2.at(right - s1.size()) - first_letter));

            if (window == target) {
                return true;
            }
        }

        return false;
    }
};
