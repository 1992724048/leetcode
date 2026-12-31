#include <algorithm>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto scheduleCourse(std::vector<std::vector<int>>& courses) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::pair<int, int>> ordered_courses;
        ordered_courses.reserve(courses.size());
        for (const std::vector<int>& course : courses) {
            ordered_courses.emplace_back(course[1], course[0]);
        }
        std::ranges::sort(ordered_courses);

        std::priority_queue<int> durations;
        int total_days = 0;
        for (const auto& [last_day, duration] : ordered_courses) {
            total_days += duration;
            durations.push(duration);
            if (total_days > last_day) {
                total_days -= durations.top();
                durations.pop();
            }
        }

        return static_cast<int>(durations.size());
    }
};
