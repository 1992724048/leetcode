#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace {

auto number_variants(const std::string& digits) -> std::vector<std::string> {
    std::vector<std::string> variants;
    const std::size_t length = digits.size();
    if (length == 1 || digits[0] != '0') {
        variants.push_back(digits);
    }

    if (digits.back() == '0') {
        return variants;
    }

    for (std::size_t dot = 1; dot < length; ++dot) {
        if (dot > 1 && digits[0] == '0') {
            continue;
        }
        variants.push_back(digits.substr(0, dot) + "." + digits.substr(dot));
    }

    return variants;
}

}  // namespace

class Solution {
public:
    auto ambiguousCoordinates(std::string s) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param, readability-identifier-length): LeetCode template requires a non-static member function with a by-value parameter and fixes the parameter name
        const std::string digits = s.substr(1, s.size() - 2);
        std::vector<std::string> result;
        for (std::size_t split = 1; split < digits.size(); ++split) {
            const std::vector<std::string> left_options = number_variants(digits.substr(0, split));
            const std::vector<std::string> right_options = number_variants(digits.substr(split));
            for (const std::string& left : left_options) {
                for (const std::string& right : right_options) {
                    std::string coordinate = "(";
                    coordinate += left;
                    coordinate += ", ";
                    coordinate += right;
                    coordinate.push_back(')');
                    result.push_back(std::move(coordinate));
                }
            }
        }

        return result;
    }
};
