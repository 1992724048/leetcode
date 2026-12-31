#include <string>
#include <utility>
#include <vector>

namespace {

constexpr int digit_base = 10;

}  // namespace

class Solution {
public:
    auto decodeString(std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template requires a non-static member function with a by-value parameter named s
        std::vector<std::pair<std::string, int>> pending;
        std::string current;
        int repeat = 0;

        for (const char symbol : s) {
            if (symbol >= '0' && symbol <= '9') {
                repeat = (repeat * digit_base) + (symbol - '0');
            } else if (symbol == '[') {
                pending.emplace_back(current, repeat);
                current.clear();
                repeat = 0;
            } else if (symbol == ']') {
                auto entry = pending.back();
                pending.pop_back();
                for (int count = 0; count < entry.second; ++count) {
                    entry.first += current;
                }
                current = std::move(entry.first);
            } else {
                current.push_back(symbol);
            }
        }

        return current;
    }
};
