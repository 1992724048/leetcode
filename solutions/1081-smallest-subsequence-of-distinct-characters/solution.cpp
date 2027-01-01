#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto smallestSubsequence(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::size_t alphabet_size = 26;
        std::array<std::size_t, alphabet_size> last_positions{};
        for (std::size_t pos = 0; pos < text.size(); ++pos) {
            const auto letter = static_cast<std::size_t>(text[pos] - 'a');
            last_positions.at(letter) = pos;
        }

        std::array<bool, alphabet_size> placed{};
        std::string result;
        for (std::size_t pos = 0; pos < text.size(); ++pos) {
            const auto letter = static_cast<std::size_t>(text[pos] - 'a');
            if (placed.at(letter)) {
                continue;
            }

            while (!result.empty() && result.back() > text[pos]) {
                const auto last_letter = static_cast<std::size_t>(result.back() - 'a');
                if (last_positions.at(last_letter) <= pos) {
                    break;
                }
                placed.at(last_letter) = false;
                result.pop_back();
            }

            result.push_back(text[pos]);
            placed.at(letter) = true;
        }

        return result;
    }
};
