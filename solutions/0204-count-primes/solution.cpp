#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto countPrimes(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (n <= 2) {
            return 0;
        }

        std::vector<bool> is_composite(static_cast<std::size_t>(n), false);
        int prime_count = 0;

        for (int candidate = 2; candidate < n; ++candidate) {
            if (is_composite.at(static_cast<std::size_t>(candidate))) {
                continue;
            }

            ++prime_count;

            const std::int64_t start = static_cast<std::int64_t>(candidate) * candidate;
            for (std::int64_t multiple = start; multiple < n; multiple += candidate) {
                is_composite.at(static_cast<std::size_t>(multiple)) = true;
            }
        }

        return prime_count;
    }
};
