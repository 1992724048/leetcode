#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace {

constexpr unsigned radix_bit_count = 11;
constexpr std::size_t radix_bucket_count = std::size_t{1} << radix_bit_count;
constexpr std::uint32_t radix_bucket_mask = static_cast<std::uint32_t>(radix_bucket_count - 1);
constexpr unsigned value_bit_count = 31;

auto radix_sort(std::vector<std::uint32_t>& values) -> void {
    std::vector<std::uint32_t> buffer(values.size());
    std::vector<std::size_t> offsets(radix_bucket_count);

    for (unsigned shift = 0; shift < value_bit_count; shift += radix_bit_count) {
        std::ranges::fill(offsets, 0);
        for (const std::uint32_t value : values) {
            ++offsets[(value >> shift) & radix_bucket_mask];
        }

        std::size_t running_total = 0;
        for (auto& offset : offsets) {
            const std::size_t bucket_size = offset;
            offset = running_total;
            running_total += bucket_size;
        }

        for (const std::uint32_t value : values) {
            buffer[offsets[(value >> shift) & radix_bucket_mask]++] = value;
        }

        values.swap(buffer);
    }
}

auto find_split_point(const std::span<const std::uint32_t> values, const std::uint32_t bit_mask) -> std::size_t {
    const auto split = std::ranges::partition_point(values, [bit_mask](const std::uint32_t value) -> bool {
        return (value & bit_mask) == 0;
    });

    return static_cast<std::size_t>(split - values.begin());
}

auto max_xor_between(const std::span<const std::uint32_t> lhs, const std::span<const std::uint32_t> rhs, const std::uint32_t bit_mask) -> std::uint32_t {
    if (bit_mask == 0) {
        return 0;
    }

    if (lhs.size() == 1 && rhs.size() == 1) {
        return (lhs.front() ^ rhs.front()) & ((bit_mask << 1U) - 1U);
    }

    const std::size_t lhs_zero_count = find_split_point(lhs, bit_mask);
    const std::size_t rhs_zero_count = find_split_point(rhs, bit_mask);

    const bool lhs_has_zero = lhs_zero_count > 0;
    const bool lhs_has_one = lhs_zero_count < lhs.size();
    const bool rhs_has_zero = rhs_zero_count > 0;
    const bool rhs_has_one = rhs_zero_count < rhs.size();

    const auto lhs_zero = lhs.first(lhs_zero_count);
    const auto lhs_one = lhs.subspan(lhs_zero_count);
    const auto rhs_zero = rhs.first(rhs_zero_count);
    const auto rhs_one = rhs.subspan(rhs_zero_count);

    std::uint32_t best = 0;
    if ((lhs_has_zero && rhs_has_one) || (lhs_has_one && rhs_has_zero)) {
        if (lhs_has_zero && rhs_has_one) {
            best = max_xor_between(lhs_zero, rhs_one, bit_mask >> 1U);
        }
        if (lhs_has_one && rhs_has_zero) {
            best = std::max(best, max_xor_between(lhs_one, rhs_zero, bit_mask >> 1U));
        }

        return bit_mask | best;
    }

    if (lhs_has_zero && rhs_has_zero) {
        best = max_xor_between(lhs_zero, rhs_zero, bit_mask >> 1U);
    }
    if (lhs_has_one && rhs_has_one) {
        best = std::max(best, max_xor_between(lhs_one, rhs_one, bit_mask >> 1U));
    }

    return best;
}

}  // namespace

class Solution {
public:
    auto findMaximumXOR(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        std::vector<std::uint32_t> values(nums.size());
        for (std::size_t index = 0; index < nums.size(); ++index) {
            values[index] = static_cast<std::uint32_t>(nums[index]);
        }

        radix_sort(values);
        const std::uint32_t diff = values.front() ^ values.back();
        if (diff == 0) {
            return 0;
        }

        const std::uint32_t top_mask = std::bit_floor(diff);
        const std::span<const std::uint32_t> all_values(values);
        const std::size_t zero_count = find_split_point(all_values, top_mask);
        const auto zero_side = all_values.first(zero_count);
        const auto one_side = all_values.subspan(zero_count);

        const std::uint32_t lower_bits = max_xor_between(zero_side, one_side, top_mask >> 1U);
        return static_cast<int>(top_mask | lower_bits);
    }
};
