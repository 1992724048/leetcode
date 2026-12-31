#include <cctype>
#include <cstddef>
#include <string>

class Solution {
public:
    auto isNumber(std::string text) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        const std::size_t length = text.size();
        std::size_t index = 0;

        auto consume_sign = [&]() -> void {
            if (index < length && (text.at(index) == '+' || text.at(index) == '-')) {
                ++index;
            }
        };

        auto consume_digits = [&]() -> bool {
            const std::size_t start = index;
            while (index < length && std::isdigit(static_cast<unsigned char>(text.at(index))) != 0) {
                ++index;
            }

            return index > start;
        };

        consume_sign();

        const bool has_integer_part = consume_digits();
        bool has_fraction_part = false;
        if (index < length && text.at(index) == '.') {
            ++index;
            has_fraction_part = consume_digits();
        }

        if (!has_integer_part && !has_fraction_part) {
            return false;
        }

        if (index < length && (text.at(index) == 'e' || text.at(index) == 'E')) {
            ++index;
            consume_sign();
            if (!consume_digits()) {
                return false;
            }
        }

        return index == length;
    }
};
