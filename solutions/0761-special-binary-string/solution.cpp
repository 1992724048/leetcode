#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {

auto make_largest(const std::string_view text) -> std::string {
    std::vector<std::string> parts;
    int balance = 0;
    std::size_t part_start = 0;
    for (std::size_t index = 0; index < text.size(); ++index) {
        balance += text[index] == '1' ? 1 : -1;
        if (balance == 0) {
            const std::string_view inner = text.substr(part_start + 1, index - part_start - 1);
            parts.push_back("1" + make_largest(inner) + "0");
            part_start = index + 1;
        }
    }

    std::sort(parts.begin(), parts.end(), [](const std::string& left, const std::string& right) -> bool {
        return left > right;
    });

    std::string result;
    for (const std::string& part : parts) {
        result += part;
    }
    return result;
}

}  // namespace

class Solution {
public:
    auto makeLargestSpecial(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        return make_largest(text);
    }
};
