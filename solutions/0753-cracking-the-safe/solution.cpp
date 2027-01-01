#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    auto crackSafe(int digit_count, int alphabet_size) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these parameters
        const auto digits = static_cast<std::size_t>(alphabet_size);
        std::size_t prefix_count = 1;
        for (int level = 1; level < digit_count; ++level) {
            prefix_count *= digits;
        }

        std::vector<std::size_t> next_digit(prefix_count, 0);
        std::vector<std::pair<std::size_t, int>> stack;
        stack.reserve(prefix_count * digits + 1);
        stack.emplace_back(0, -1);

        std::string reversed_digits;
        reversed_digits.reserve(prefix_count * digits);

        while (!stack.empty()) {
            const auto [node, incoming_digit] = stack.back();
            if (next_digit[node] < digits) {
                const std::size_t digit = next_digit[node];
                ++next_digit[node];
                const std::size_t next_node = (node * digits + digit) % prefix_count;
                stack.emplace_back(next_node, static_cast<int>(digit));
            } else {
                stack.pop_back();
                if (incoming_digit >= 0) {
                    reversed_digits.push_back(static_cast<char>('0' + incoming_digit));
                }
            }
        }

        std::reverse(reversed_digits.begin(), reversed_digits.end());
        return std::string(static_cast<std::size_t>(digit_count - 1), '0') + reversed_digits;
    }
};
