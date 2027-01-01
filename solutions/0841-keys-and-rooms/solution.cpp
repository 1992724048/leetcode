#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto canVisitAllRooms(std::vector<std::vector<int>>& rooms) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int count = static_cast<int>(rooms.size());
        std::vector<std::uint8_t> visited(static_cast<std::size_t>(count), 0);
        std::vector<int> pending;
        pending.push_back(0);
        visited[0] = 1;
        int reached = 1;

        while (!pending.empty()) {
            const int room = pending.back();
            pending.pop_back();
            for (const int key : rooms[room]) {
                if (visited[key] == 0) {
                    visited[key] = 1;
                    ++reached;
                    pending.push_back(key);
                }
            }
        }

        return reached == count;
    }
};
