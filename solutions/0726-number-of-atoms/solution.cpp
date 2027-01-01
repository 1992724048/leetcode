#include <cctype>
#include <cstddef>
#include <map>
#include <string>
#include <string_view>

namespace {

constexpr int decimal_base = 10;

auto read_number(std::string_view formula, std::size_t& position) -> int {
    const std::size_t start = position;
    while (position < formula.size() && std::isdigit(static_cast<unsigned char>(formula[position])) != 0) {
        ++position;
    }

    if (start == position) {
        return 1;
    }

    int value = 0;
    for (std::size_t index = start; index < position; ++index) {
        value = (value * decimal_base) + (formula[index] - '0');
    }

    return value;
}

auto parse_group(std::string_view formula, std::size_t& position) -> std::map<std::string, int> {
    std::map<std::string, int> counts;
    while (position < formula.size() && formula[position] != ')') {
        if (formula[position] == '(') {
            ++position;
            const std::map<std::string, int> inside = parse_group(formula, position);
            ++position;
            const int multiplier = read_number(formula, position);
            for (const auto& [name, count] : inside) {
                counts[name] += count * multiplier;
            }

            continue;
        }

        const std::size_t start = position;
        ++position;
        while (position < formula.size() && std::islower(static_cast<unsigned char>(formula[position])) != 0) {
            ++position;
        }

        std::string name(formula.substr(start, position - start));
        counts[name] += read_number(formula, position);
    }

    return counts;
}

}  // namespace

class Solution {
public:
    auto countOfAtoms(std::string formula) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::size_t position = 0;
        const std::map<std::string, int> counts = parse_group(formula, position);

        std::string result;
        for (const auto& [name, count] : counts) {
            result += name;
            if (count > 1) {
                result += std::to_string(count);
            }
        }

        return result;
    }
};
