#include <cstddef>
#include <queue>
#include <vector>

class Solution {
public:
    auto possibleBipartition(int person_count, std::vector<std::vector<int>>& dislikes) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        std::vector<std::vector<int>> graph(static_cast<std::size_t>(person_count) + 1);
        for (const std::vector<int>& link : dislikes) {
            const int first = link[0];
            const int second = link[1];
            graph[static_cast<std::size_t>(first)].push_back(second);
            graph[static_cast<std::size_t>(second)].push_back(first);
        }

        std::vector<int> group(static_cast<std::size_t>(person_count) + 1, -1);
        std::queue<int> pending;
        for (int person = 1; person <= person_count; ++person) {
            if (group[static_cast<std::size_t>(person)] != -1) {
                continue;
            }

            group[static_cast<std::size_t>(person)] = 0;
            pending.push(person);
            while (!pending.empty()) {
                const int current = pending.front();
                pending.pop();
                for (const int neighbor : graph[static_cast<std::size_t>(current)]) {
                    if (group[static_cast<std::size_t>(neighbor)] == -1) {
                        group[static_cast<std::size_t>(neighbor)] = 1 - group[static_cast<std::size_t>(current)];
                        pending.push(neighbor);
                    } else if (group[static_cast<std::size_t>(neighbor)] == group[static_cast<std::size_t>(current)]) {
                        return false;
                    }
                }
            }
        }

        return true;
    }
};
