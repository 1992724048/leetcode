#include <stdexcept>
#include <string>
#include <utility>

namespace {

auto parse_complex(const std::string& text) -> std::pair<int, int> {
    const std::size_t plus_pos = text.find('+', 1);
    if (plus_pos == std::string::npos) {
        throw std::invalid_argument("complex number must contain '+'");
    }

    const int real_part = std::stoi(text.substr(0, plus_pos));
    const int imag_part = std::stoi(text.substr(plus_pos + 1, text.size() - plus_pos - 2));

    return {real_part, imag_part};
}

}  // namespace

class Solution {
public:
    auto complexNumberMultiply(std::string num1, std::string num2) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static signature and the by-value parameters
        const auto [real_a, imag_a] = parse_complex(num1);
        const auto [real_b, imag_b] = parse_complex(num2);

        const int real_part = (real_a * real_b) - (imag_a * imag_b);
        const int imag_part = (real_a * imag_b) + (imag_a * real_b);

        return std::to_string(real_part) + "+" + std::to_string(imag_part) + "i";
    }
};
