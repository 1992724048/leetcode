#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr std::size_t brute_force_limit = 24;
constexpr unsigned small_bits = 4;
constexpr unsigned medium_bits = 8;
constexpr unsigned large_bits = 12;
constexpr unsigned full_bits = 16;
constexpr unsigned small_limit = 1U << small_bits;
constexpr unsigned medium_limit = 1U << medium_bits;
constexpr unsigned large_limit = 1U << large_bits;

template <unsigned BitCount>
auto count_domain(const std::vector<int>& nums) -> int {
    constexpr std::size_t mask_count = std::size_t{1} << BitCount;

    std::vector<unsigned> superset_count(mask_count, 0);
    for (const int value : nums) {
        ++superset_count[static_cast<std::size_t>(value)];
    }

    for (unsigned bit = 0; bit < BitCount; ++bit) {
        const std::size_t flag = std::size_t{1} << bit;
        for (std::size_t base = 0; base < mask_count; base += flag * 2) {
            for (std::size_t offset = 0; offset < flag; ++offset) {
                superset_count[base + offset] += superset_count[base + offset + flag];
            }
        }
    }

    // Inclusion-exclusion over bit subsets: sum (-1)^popcount(S) * superset(S)^3.
    // Unsigned wraparound keeps intermediate subtraction defined; the final sum fits int.
    std::uint64_t total = 0;
    for (std::size_t mask = 0; mask < mask_count; ++mask) {
        const std::uint64_t count = superset_count[mask];
        const std::uint64_t cube = count * count * count;
        const auto subset_popcount = static_cast<std::size_t>(std::popcount(static_cast<unsigned>(mask)));
        const bool even_subset = (subset_popcount & std::size_t{1}) == 0;
        total += even_subset ? cube : 0ULL - cube;
    }
    return static_cast<int>(total);
}

auto count_small_input(const std::vector<int>& nums) -> int {
    std::uint64_t total = 0;
    for (const int first : nums) {
        const auto first_bits_value = static_cast<unsigned>(first);
        for (const int second : nums) {
            const unsigned pair_and = first_bits_value & static_cast<unsigned>(second);
            for (const int third : nums) {
                total += (pair_and & static_cast<unsigned>(third)) == 0 ? 1U : 0U;
            }
        }
    }
    return static_cast<int>(total);
}

}  // namespace

class Solution {
public:
    auto countTriplets(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::vector<int>& values = nums;
        const std::size_t count = values.size();
        if (count <= brute_force_limit) {
            return count_small_input(values);
        }

        unsigned combined = 0;
        unsigned common = ~0U;
        for (const int value : values) {
            combined |= static_cast<unsigned>(value);
            common &= static_cast<unsigned>(value);
        }
        if (combined == common) {
            if (combined != 0) {
                return 0;
            }
            const auto side = static_cast<std::uint64_t>(count);
            return static_cast<int>(side * side * side);
        }

        if (combined < small_limit) {
            return count_domain<small_bits>(values);
        }
        if (combined < medium_limit) {
            return count_domain<medium_bits>(values);
        }
        if (combined < large_limit) {
            return count_domain<large_bits>(values);
        }
        return count_domain<full_bits>(values);
    }
};
