#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <vector>

class Solution {
public:
    auto findMinMoves(std::vector<int>& machines) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        const int count = static_cast<int>(machines.size());
        std::int64_t total = 0;
        for (const int dresses : machines) {
            total += dresses;
        }

        if (total % count != 0) {
            return -1;
        }

        const std::int64_t average = total / count;
        std::int64_t balance = 0;
        std::int64_t max_surplus = 0;
        std::int64_t moves = 0;
        for (const int dresses : machines) {
            const std::int64_t excess = static_cast<std::int64_t>(dresses) - average;
            balance += excess;
            max_surplus = std::max(max_surplus, excess);
            moves = std::max({moves, std::abs(balance), max_surplus});
        }

        return static_cast<int>(moves);
    }
};
