#include <algorithm>
#include <cstdint>

namespace {

constexpr std::int64_t decimal_radix = 10;

auto count_prefix_range(std::int64_t first, std::int64_t next_prefix, std::int64_t limit) -> std::int64_t {  // NOLINT(bugprone-easily-swappable-parameters): the prefix bounds and the upper limit are positional arguments
    std::int64_t total = 0;

    while (first <= limit) {
        total += std::min(limit + 1, next_prefix) - first;
        first *= decimal_radix;
        next_prefix *= decimal_radix;
    }

    return total;
}

}  // namespace

class Solution {
public:
    auto findKthNumber(int n, int rank) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the (n, k) parameter order
        const auto limit = static_cast<std::int64_t>(n);
        std::int64_t current = 1;
        auto remaining = static_cast<std::int64_t>(rank) - 1;

        while (remaining > 0) {
            const std::int64_t subtree_size = count_prefix_range(current, current + 1, limit);
            if (subtree_size <= remaining) {
                remaining -= subtree_size;
                ++current;
            } else {
                current *= decimal_radix;
                --remaining;
            }
        }

        return static_cast<int>(current);
    }
};
