#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto nthSuperUglyNumber(int n, std::vector<int>& primes) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const std::size_t prime_count = primes.size();
        std::vector<long long> ugly(static_cast<std::size_t>(n), 0);
        ugly[0] = 1;
        std::vector<std::size_t> indices(prime_count, 0);
        std::vector<long long> candidates(prime_count, 0);
        for (std::size_t slot = 0; slot < prime_count; ++slot) {
            candidates[slot] = primes[slot];
        }

        for (int order = 1; order < n; ++order) {
            long long next_value = candidates[0];
            for (const long long candidate : candidates) {
                next_value = std::min(next_value, candidate);
            }
            ugly[static_cast<std::size_t>(order)] = next_value;

            for (std::size_t slot = 0; slot < prime_count; ++slot) {
                if (candidates[slot] == next_value) {
                    ++indices[slot];
                    candidates[slot] = ugly[indices[slot]] * primes[slot];
                }
            }
        }

        return static_cast<int>(ugly[static_cast<std::size_t>(n - 1)]);
    }
};
