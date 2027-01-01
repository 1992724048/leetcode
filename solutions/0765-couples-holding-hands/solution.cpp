#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto minSwapsCouples(std::vector<int>& row) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t seat_count = row.size();
        std::vector<int> seat_of(seat_count);
        for (std::size_t seat = 0; seat < seat_count; ++seat) {
            seat_of[static_cast<std::size_t>(row[seat])] = static_cast<int>(seat);
        }

        int swaps = 0;
        for (std::size_t seat = 0; seat < seat_count; seat += 2) {
            const int partner = static_cast<int>(static_cast<unsigned int>(row[seat]) ^ 1U);
            if (row[seat + 1] == partner) {
                continue;
            }
            const auto partner_seat = static_cast<std::size_t>(seat_of[static_cast<std::size_t>(partner)]);
            const int displaced = row[seat + 1];
            std::swap(row[seat + 1], row[partner_seat]);
            seat_of[static_cast<std::size_t>(partner)] = static_cast<int>(seat + 1);
            seat_of[static_cast<std::size_t>(displaced)] = static_cast<int>(partner_seat);
            ++swaps;
        }
        return swaps;
    }
};
