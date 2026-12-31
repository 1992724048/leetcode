#include <cstddef>
#include <queue>
#include <vector>

class Solution {
public:
    auto findOrder(int num_courses, std::vector<std::vector<int>>& prerequisites) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto course_count = static_cast<std::size_t>(num_courses);
        std::vector<std::vector<int>> dependents(course_count);
        std::vector<int> indegree(course_count, 0);

        for (const auto& prerequisite : prerequisites) {
            const int course = prerequisite[0];
            const int required = prerequisite[1];
            dependents[static_cast<std::size_t>(required)].push_back(course);
            ++indegree[static_cast<std::size_t>(course)];
        }

        std::queue<int> ready;
        for (std::size_t course = 0; course < course_count; ++course) {
            if (indegree[course] == 0) {
                ready.push(static_cast<int>(course));
            }
        }

        std::vector<int> order;
        order.reserve(course_count);
        while (!ready.empty()) {
            const int current = ready.front();
            ready.pop();
            order.push_back(current);

            for (const int next : dependents[static_cast<std::size_t>(current)]) {
                const auto next_index = static_cast<std::size_t>(next);
                --indegree[next_index];
                if (indegree[next_index] == 0) {
                    ready.push(next);
                }
            }
        }

        if (order.size() != course_count) {
            return {};
        }

        return order;
    }
};
