#include <cstddef>
#include <string>

class Solution {
public:
    auto maskPII(std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter and parameter name s
        constexpr std::size_t local_length = 10;
        constexpr std::size_t visible_length = 4;

        const std::size_t at_sign = s.find('@');
        if (at_sign != std::string::npos) {
            std::string result;
            result.reserve(s.size());
            result.push_back(to_lower_letter(s.front()));
            result.append("*****");
            result.push_back(to_lower_letter(s[at_sign - 1]));
            for (std::size_t index = at_sign; index < s.size(); ++index) {
                result.push_back(to_lower_letter(s[index]));
            }
            return result;
        }

        std::string digits;
        digits.reserve(s.size());
        for (const char symbol : s) {
            if (symbol >= '0' && symbol <= '9') {
                digits.push_back(symbol);
            }
        }

        std::string result;
        const std::size_t country_length = digits.size() - local_length;
        if (country_length > 0) {
            result.push_back('+');
            result.append(country_length, '*');
            result.push_back('-');
        }
        result.append("***-***-");
        result.append(digits, digits.size() - visible_length, visible_length);
        return result;
    }

private:
    static auto to_lower_letter(char letter) -> char {
        if (letter >= 'A' && letter <= 'Z') {
            return static_cast<char>(letter - 'A' + 'a');
        }
        return letter;
    }
};
