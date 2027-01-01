#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

class Solution {
public:
    auto distinctSubseqII(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::int64_t kModulus = 1'000'000'007;
        constexpr std::size_t kAlphabetSize = 26;
        std::array<std::int64_t, kAlphabetSize> previous_total{};
        std::int64_t total = 1;

        for (const char symbol : text) {
            const auto index = static_cast<std::size_t>(symbol - 'a');
            const std::int64_t old_total = total;
            total = ((total * 2) - previous_total.at(index)) % kModulus;
            if (total < 0) {
                total += kModulus;
            }
            previous_total.at(index) = old_total;
        }

        return static_cast<int>((total - 1 + kModulus) % kModulus);
    }
};
