#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

class Solution {
public:
    auto knightDialer(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::int64_t kModulus = 1'000'000'007;
        const std::vector<std::vector<int>> neighbours{
            {4, 6},
            {6, 8},
            {7, 9},
            {4, 8},
            {0, 3, 9},
            {},
            {0, 1, 7},
            {2, 6},
            {1, 3},
            {2, 4},
        };
        const std::size_t digit_count = neighbours.size();
        std::vector<std::int64_t> counts(digit_count, 1);

        for (int step = 1; step < n; ++step) {
            std::vector<std::int64_t> next(digit_count, 0);
            for (std::size_t digit = 0; digit < digit_count; ++digit) {
                for (const int predecessor : neighbours[digit]) {
                    next[digit] += counts[static_cast<std::size_t>(predecessor)];
                }

                next[digit] %= kModulus;
            }

            counts = std::move(next);
        }

        std::int64_t total = 0;
        for (const std::int64_t value : counts) {
            total = (total + value) % kModulus;
        }

        return static_cast<int>(total);
    }
};
