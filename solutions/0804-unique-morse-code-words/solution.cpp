#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;

constexpr std::array<std::string_view, alphabet_size> morse_codes{
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..",
};

}  // namespace

class Solution {
public:
    auto uniqueMorseRepresentations(std::vector<std::string>& words) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and parameter type
        std::unordered_set<std::string> seen;
        for (const std::string& word : words) {
            std::string encoded;
            for (const char letter : word) {
                const std::string_view code = morse_codes.at(static_cast<std::size_t>(letter - 'a'));
                encoded.append(code.data(), code.size());
            }
            seen.insert(std::move(encoded));
        }

        return static_cast<int>(seen.size());
    }
};
