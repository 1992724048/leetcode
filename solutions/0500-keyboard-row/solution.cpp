#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr std::array<std::string_view, 3> keyboard_rows{"qwertyuiop", "asdfghjkl", "zxcvbnm"};

auto keyboard_row_of(const char letter) -> int {
    const char lowercase = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
    for (std::size_t row = 0; row < keyboard_rows.size(); ++row) {
        if (keyboard_rows.at(row).find(lowercase) != std::string_view::npos) {
            return static_cast<int>(row);
        }
    }

    return -1;
}

}  // namespace

class Solution {
public:
    auto findWords(std::vector<std::string>& words) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template fixes the signature
        std::vector<std::string> single_row_words;

        for (const std::string& word : words) {
            const int target_row = keyboard_row_of(word.front());
            const bool same_row = std::ranges::all_of(word, [target_row](const char letter) -> bool {
                return keyboard_row_of(letter) == target_row;
            });
            if (same_row) {
                single_row_words.push_back(word);
            }
        }

        return single_row_words;
    }
};
