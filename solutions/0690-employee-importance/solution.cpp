#include <cstddef>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto getImportance(std::vector<Employee*> employees, int employee_id) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::unordered_map<int, const Employee*> employee_by_id;
        employee_by_id.reserve(employees.size());
        for (const Employee* employee : employees) {
            employee_by_id[employee->id] = employee;
        }

        int total_importance = 0;
        std::vector<const Employee*> stack;
        stack.push_back(employee_by_id.at(employee_id));
        while (!stack.empty()) {
            const Employee* current = stack.back();
            stack.pop_back();
            total_importance += current->importance;
            for (const int subordinate_id : current->subordinates) {
                stack.push_back(employee_by_id.at(subordinate_id));
            }
        }

        return total_importance;
    }
};
