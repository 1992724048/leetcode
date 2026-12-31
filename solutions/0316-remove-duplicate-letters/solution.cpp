#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto removeDuplicateLetters(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and by-value parameter
        constexpr std::size_t alphabet_size = 26;
        constexpr char first_letter = 'a';

        std::array<std::size_t, alphabet_size> last_position{};
        for (std::size_t index = 0; index < text.size(); ++index) {
            last_position.at(static_cast<std::size_t>(text[index] - first_letter)) = index;
        }

        std::array<bool, alphabet_size> placed{};
        std::string result;
        for (std::size_t index = 0; index < text.size(); ++index) {
            const auto slot = static_cast<std::size_t>(text[index] - first_letter);
            if (placed.at(slot)) {
                continue;
            }

            while (!result.empty()) {
                const auto top_slot = static_cast<std::size_t>(result.back() - first_letter);
                if (result.back() <= text[index] || last_position.at(top_slot) <= index) {
                    break;
                }
                placed.at(top_slot) = false;
                result.pop_back();
            }

            result.push_back(text[index]);
            placed.at(slot) = true;
        }

        return result;
    }
};
