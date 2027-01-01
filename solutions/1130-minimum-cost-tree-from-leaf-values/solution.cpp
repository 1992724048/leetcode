#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto mctFromLeafValues(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> mono_stack;
        int total = 0;

        for (const int value : arr) {
            while (!mono_stack.empty() && mono_stack.back() <= value) {
                const int middle = mono_stack.back();
                mono_stack.pop_back();
                if (mono_stack.empty()) {
                    total += middle * value;
                } else {
                    total += middle * std::min(mono_stack.back(), value);
                }
            }
            mono_stack.push_back(value);
        }

        while (mono_stack.size() > 1) {
            const int middle = mono_stack.back();
            mono_stack.pop_back();
            total += middle * mono_stack.back();
        }

        return total;
    }
};
