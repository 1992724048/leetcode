#include <bit>
#include <cstdint>
#include <vector>

namespace {
constexpr int bits_per_int = 32;
constexpr std::uint32_t lowest_bit = 1U;
constexpr int occurrence_modulus = 3;
}  // namespace

class Solution {
public:
    auto singleNumber(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        std::uint32_t single_bits = 0;

        for (int bit = 0; bit < bits_per_int; ++bit) {
            int set_count = 0;
            for (const int value : nums) {
                if (((static_cast<std::uint32_t>(value) >> bit) & lowest_bit) != 0U) {
                    ++set_count;
                }
            }

            if (set_count % occurrence_modulus != 0) {
                single_bits |= (lowest_bit << bit);
            }
        }

        return std::bit_cast<int>(single_bits);
    }
};
