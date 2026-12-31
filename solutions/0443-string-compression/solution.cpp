#include <array>
#include <cstddef>
#include <vector>

namespace {

constexpr std::size_t digit_capacity = 16;
constexpr std::size_t decimal_base = 10;

}  // namespace

class Solution {
public:
    auto compress(std::vector<char>& chars) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t write = 0;
        std::size_t read = 0;

        while (read < chars.size()) {
            const char group_char = chars.at(read);
            std::size_t run_end = read + 1;
            while (run_end < chars.size() && chars.at(run_end) == group_char) {
                ++run_end;
            }

            const std::size_t run_length = run_end - read;
            chars.at(write) = group_char;
            ++write;

            if (run_length > 1) {
                std::array<char, digit_capacity> digits{};
                std::size_t digit_count = 0;
                for (std::size_t remaining = run_length; remaining > 0; remaining /= decimal_base) {
                    digits.at(digit_count) = static_cast<char>('0' + (remaining % decimal_base));
                    ++digit_count;
                }

                while (digit_count > 0) {
                    --digit_count;
                    chars.at(write) = digits.at(digit_count);
                    ++write;
                }
            }

            read = run_end;
        }

        return static_cast<int>(write);
    }
};
