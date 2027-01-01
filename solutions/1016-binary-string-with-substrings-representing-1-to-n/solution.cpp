#include <algorithm>
#include <cstddef>
#include <string>

namespace {

auto to_binary(const int value) -> std::string {
    std::string digits;
    for (auto bits = static_cast<unsigned int>(value); bits > 0; bits >>= 1U) {
        digits.push_back(static_cast<char>('0' + (bits & 1U)));
    }

    std::ranges::reverse(digits);
    return digits;
}

}  // namespace

class Solution {
public:
    auto queryString(std::string source, int n) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        // 区间 (n/2, n] 内每个数都是互不相同的 k 位二进制串，都须是 source 的子串；而长度 L 的 source 至多有 L 个 k 位子串，
        // 故 ceil(n/2) <= L，即 n > 2L 时必然无解，此时直接返回 false，无需逐个枚举。
        const int max_possible_target = 2 * static_cast<int>(source.size());
        if (n > max_possible_target) {
            return false;
        }

        for (int value = 1; value <= n; ++value) {
            const std::string pattern = to_binary(value);
            // NOLINTNEXTLINE(readability-container-contains): MSVC C++20 门禁不支持 C++23 的 std::string::contains
            const bool present = source.find(pattern) != std::string::npos;
            if (!present) {
                return false;
            }
        }

        return true;
    }
};
