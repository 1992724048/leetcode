#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t ascii_table_size = 128;

auto char_index(char letter) -> std::size_t {
    return static_cast<std::size_t>(static_cast<unsigned char>(letter));
}

}  // namespace

class Solution {
public:
    auto frequencySort(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::array<int, ascii_table_size> counts{};
        for (const char letter : text) {
            ++counts.at(char_index(letter));
        }

        std::vector<char> letters;
        for (std::size_t code = 0; code < counts.size(); ++code) {
            if (counts.at(code) > 0) {
                letters.push_back(static_cast<char>(code));
            }
        }

        std::ranges::sort(letters, [&counts](char left, char right) -> bool {
            return counts.at(char_index(left)) > counts.at(char_index(right));
        });

        std::string sorted;
        sorted.reserve(text.size());
        for (const char letter : letters) {
            sorted.append(static_cast<std::size_t>(counts.at(char_index(letter))), letter);
        }

        return sorted;
    }
};
