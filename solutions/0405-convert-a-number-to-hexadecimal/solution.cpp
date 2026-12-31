#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

class Solution {
public:
    auto toHex(int value) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        constexpr std::string_view hex_digits = "0123456789abcdef";

        auto remaining = static_cast<std::uint32_t>(value);
        if (remaining == 0) {
            return "0";
        }

        std::string result;
        while (remaining != 0) {
            const auto nibble = static_cast<std::size_t>(remaining & 0xFU);
            result.push_back(hex_digits[nibble]);
            remaining >>= 4;
        }

        std::ranges::reverse(result);
        return result;
    }
};
