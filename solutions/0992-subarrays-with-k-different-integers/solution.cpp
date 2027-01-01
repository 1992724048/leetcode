#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr std::uint32_t kUint16Mask = 0xFFFFU;
constexpr std::uint32_t kWideStep = 1U;
constexpr std::uint32_t kNarrowStep = 1U << 16U;

auto count_exactly_one(const std::vector<int>& nums) -> long long {
    long long total = 0;
    std::size_t run_length = 1;
    for (std::size_t i = 1; i < nums.size(); ++i) {
        if (nums[i] == nums[i - 1]) {
            ++run_length;
        } else {
            run_length = 1;
        }
        total += static_cast<long long>(run_length);
    }
    return nums.empty() ? 0 : total + 1;
}

auto count_exact_k(const std::vector<int>& nums, const int distinct_limit) -> long long {
    const std::size_t size = nums.size();
    const std::size_t domain_size = size + 1;

    // 低 16 位存「至多 k 个不同值」窗口计数，高 16 位存「至多 k-1 个不同值」窗口计数；
    // 两个计数均不超过长度 <= 20000，不会跨半区进位。工作区跨调用复用，避免重复分配。
    static std::vector<std::uint32_t> packed_counts;
    if (packed_counts.size() < domain_size) {
        packed_counts.assign(domain_size, 0U);
    } else {
        std::fill_n(packed_counts.data(), domain_size, 0U);
    }

    std::uint32_t* const counts = packed_counts.data();
    const int* const data = nums.data();
    const int* const end = data + size;
    const int* wide_left = data;
    const int* narrow_left = data;
    long long total = 0;
    int wide_distinct = 0;
    int narrow_distinct = 0;

    for (const int* right = data; right != end; ++right) {
        const int value = *right;
        const std::uint32_t previous = counts[value];
        counts[value] = previous + kWideStep + kNarrowStep;
        wide_distinct += static_cast<int>((previous & kUint16Mask) == 0U);
        narrow_distinct += static_cast<int>(previous < kNarrowStep);

        while (wide_distinct > distinct_limit) {
            const int dropped = *wide_left++;
            const std::uint32_t updated = counts[dropped] - kWideStep;
            counts[dropped] = updated;
            wide_distinct -= static_cast<int>((updated & kUint16Mask) == 0U);
        }

        while (narrow_distinct >= distinct_limit) {
            const int dropped = *narrow_left++;
            const std::uint32_t updated = counts[dropped] - kNarrowStep;
            counts[dropped] = updated;
            narrow_distinct -= static_cast<int>(updated < kNarrowStep);
        }

        total += static_cast<long long>(narrow_left - wide_left);
    }

    return total;
}

}  // namespace

class Solution {
public:
    auto subarraysWithKDistinct(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        if (k <= 0) {
            return 0;
        }
        const long long exact = k == 1 ? count_exactly_one(nums) : count_exact_k(nums, k);
        return static_cast<int>(exact);
    }
};
