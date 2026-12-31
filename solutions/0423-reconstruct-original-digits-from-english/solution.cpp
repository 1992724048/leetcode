#include <array>
#include <cstddef>
#include <string>

namespace {

auto letter_slot(const char letter) -> std::size_t {
    return static_cast<std::size_t>(letter - 'a');
}

}  // namespace

class Solution {
public:
    auto originalDigits(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        constexpr std::size_t letter_kinds = 26;
        constexpr std::size_t digit_kinds = 10;

        std::array<int, letter_kinds> letter_count{};
        for (const char letter : text) {
            ++letter_count.at(letter_slot(letter));
        }

        const auto count_of = [&letter_count](const char letter) -> int {
            return letter_count.at(letter_slot(letter));
        };

        const std::array<int, digit_kinds> digit_count{
            count_of('z'),
            count_of('o') - count_of('z') - count_of('w') - count_of('u'),
            count_of('w'),
            count_of('h') - count_of('g'),
            count_of('u'),
            count_of('f') - count_of('u'),
            count_of('x'),
            count_of('s') - count_of('x'),
            count_of('g'),
            count_of('i') - count_of('f') + count_of('u') - count_of('x') - count_of('g'),
        };

        std::string digits;
        digits.reserve(text.size());
        for (std::size_t digit = 0; digit < digit_kinds; ++digit) {
            digits.append(static_cast<std::size_t>(digit_count.at(digit)), static_cast<char>('0' + static_cast<int>(digit)));
        }

        return digits;
    }
};
