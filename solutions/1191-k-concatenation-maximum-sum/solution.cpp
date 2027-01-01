#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr std::int64_t concatenation_modulus = 1'000'000'007;

auto max_subarray_sum(const std::vector<int>& values) -> std::int64_t {
    std::int64_t best = 0;
    std::int64_t current = 0;
    for (const int value : values) {
        current = std::max<std::int64_t>(0, current + value);
        best = std::max(best, current);
    }
    return best;
}

}  // namespace

class Solution {
public:
    auto kConcatenationMaxSum(std::vector<int>& arr, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        std::int64_t total = 0;
        std::int64_t max_prefix = 0;
        for (const int value : arr) {
            total += value;
            max_prefix = std::max(max_prefix, total);
        }

        std::int64_t max_suffix = 0;
        std::int64_t suffix_sum = 0;
        for (std::size_t offset = arr.size(); offset > 0; --offset) {
            suffix_sum += arr[offset - 1];
            max_suffix = std::max(max_suffix, suffix_sum);
        }

        if (k == 1) {
            return static_cast<int>(max_subarray_sum(arr) % concatenation_modulus);
        }

        std::vector<int> doubled(arr.begin(), arr.end());
        doubled.insert(doubled.end(), arr.begin(), arr.end());
        std::int64_t best = max_subarray_sum(doubled);
        if (total > 0) {
            const std::int64_t middle_copies = static_cast<std::int64_t>(k) - 2;
            best = std::max(best, max_suffix + max_prefix + (middle_copies * total));
        }

        return static_cast<int>(best % concatenation_modulus);
    }
};
