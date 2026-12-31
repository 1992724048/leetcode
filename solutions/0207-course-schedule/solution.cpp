#include <cstddef>
#include <vector>

class Solution {
public:
    auto canFinish(int num_courses, std::vector<std::vector<int>>& prerequisites) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::vector<int>> dependents(static_cast<std::size_t>(num_courses));
        std::vector<int> pending_prerequisites(static_cast<std::size_t>(num_courses), 0);

        for (const auto& requirement : prerequisites) {
            const int course = requirement.at(0);
            const int prerequisite = requirement.at(1);
            dependents.at(static_cast<std::size_t>(prerequisite)).push_back(course);
            ++pending_prerequisites.at(static_cast<std::size_t>(course));
        }

        std::vector<int> ready_courses;
        for (int course = 0; course < num_courses; ++course) {
            if (pending_prerequisites.at(static_cast<std::size_t>(course)) == 0) {
                ready_courses.push_back(course);
            }
        }

        int finished_count = 0;
        while (!ready_courses.empty()) {
            const int course = ready_courses.back();
            ready_courses.pop_back();
            ++finished_count;

            for (const int dependent : dependents.at(static_cast<std::size_t>(course))) {
                const auto dependent_index = static_cast<std::size_t>(dependent);
                --pending_prerequisites.at(dependent_index);
                if (pending_prerequisites.at(dependent_index) == 0) {
                    ready_courses.push_back(dependent);
                }
            }
        }

        return finished_count == num_courses;
    }
};
