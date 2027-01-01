#include <string>
#include <vector>

namespace {

constexpr int kAlphabetSize = 26;

}  // namespace

class Solution {
public:
    auto shiftingLetters(std::string text, std::vector<int>& shifts) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int suffix = 0;
        for (int index = static_cast<int>(text.size()) - 1; index >= 0; --index) {
            suffix = (suffix + (shifts[index] % kAlphabetSize)) % kAlphabetSize;
            const int letter = text[index] - 'a';
            text[index] = static_cast<char>('a' + ((letter + suffix) % kAlphabetSize));
        }

        return text;
    }
};
