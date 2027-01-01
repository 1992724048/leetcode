#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto superEggDrop(int egg_count, int floor_count) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        std::vector<int> covered_floors(static_cast<std::size_t>(egg_count) + 1, 0);

        int moves = 0;
        while (covered_floors[static_cast<std::size_t>(egg_count)] < floor_count) {
            ++moves;
            for (int eggs = egg_count; eggs >= 1; --eggs) {
                const std::int64_t combined =
                    static_cast<std::int64_t>(covered_floors[static_cast<std::size_t>(eggs)]) +
                    covered_floors[static_cast<std::size_t>(eggs - 1)] + 1;
                covered_floors[static_cast<std::size_t>(eggs)] =
                    static_cast<int>(std::min<std::int64_t>(combined, floor_count));
            }
        }

        return moves;
    }
};
