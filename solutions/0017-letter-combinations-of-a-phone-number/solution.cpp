#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr std::array<std::string_view, 8> digit_letters{
    "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
};

auto backtrack(const std::string& digits, std::size_t index, std::string& current, std::vector<std::string>& combinations) -> void {
    if (index == digits.size()) {
        combinations.push_back(current);
        return;
    }

    const std::string_view letters = digit_letters.at(static_cast<std::size_t>(digits[index] - '2'));
    for (const char letter : letters) {
        current.push_back(letter);
        backtrack(digits, index + 1, current, combinations);
        current.pop_back();
    }
}

}  // namespace

class Solution {
public:
    auto letterCombinations(std::string digits) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        if (digits.empty()) {
            return {};
        }

        std::vector<std::string> combinations;
        std::string current;
        backtrack(digits, 0, current, combinations);

        return combinations;
    }
};
