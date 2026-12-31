#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;

auto letter_slot(const char letter) -> std::size_t {
    return static_cast<std::size_t>(letter - 'a');
}

}  // namespace

class Solution {
public:
    auto findAnagrams(std::string text, std::string pattern) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with by-value parameters in this order
        std::vector<int> indices;
        if (pattern.size() > text.size()) {
            return indices;
        }

        std::array<int, alphabet_size> expected{};
        for (const char letter : pattern) {
            ++expected.at(letter_slot(letter));
        }

        std::array<int, alphabet_size> window{};
        for (std::size_t index = 0; index < pattern.size(); ++index) {
            ++window.at(letter_slot(text.at(index)));
        }

        const std::size_t last_start = text.size() - pattern.size();
        for (std::size_t start = 0; start <= last_start; ++start) {
            if (window == expected) {
                indices.push_back(static_cast<int>(start));
            }

            if (start == last_start) {
                break;
            }

            --window.at(letter_slot(text.at(start)));
            ++window.at(letter_slot(text.at(start + pattern.size())));
        }

        return indices;
    }
};
