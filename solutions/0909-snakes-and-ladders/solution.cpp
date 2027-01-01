#include <cstddef>
#include <vector>

class Solution {
public:
    auto snakesAndLadders(std::vector<std::vector<int>>& board) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::size_t kDiceSteps = 6;
        const std::size_t size = board.size();
        const std::size_t square_count = size * size;
        std::vector<int> jumps(square_count + 1, -1);

        for (std::size_t square = 1; square <= square_count; ++square) {
            const std::size_t offset = square - 1;
            const std::size_t row_from_bottom = offset / size;
            const std::size_t column_offset = offset % size;
            const std::size_t row = size - 1 - row_from_bottom;
            const std::size_t column = (row_from_bottom % 2 == 0) ? column_offset : size - 1 - column_offset;
            jumps[square] = board[row][column];
        }

        std::vector<int> distance(square_count + 1, -1);
        std::vector<std::size_t> queue;
        queue.reserve(square_count);
        queue.push_back(1);
        distance[1] = 0;

        for (std::size_t head = 0; head < queue.size(); ++head) {
            const std::size_t current = queue[head];
            if (current == square_count) {
                return distance[current];
            }

            for (std::size_t step = 1; step <= kDiceSteps; ++step) {
                const std::size_t rolled = current + step;
                if (rolled > square_count) {
                    break;
                }
                const int jump = jumps[rolled];
                const std::size_t next = (jump == -1) ? rolled : static_cast<std::size_t>(jump);
                if (distance[next] != -1) {
                    continue;
                }
                distance[next] = distance[current] + 1;
                queue.push_back(next);
            }
        }

        return -1;
    }
};
