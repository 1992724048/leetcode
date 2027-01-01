#include <cstddef>
#include <vector>

class Solution {
public:
    auto validateStackSequences(std::vector<int>& pushed, std::vector<int>& popped) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> simulated_stack;
        simulated_stack.reserve(pushed.size());
        std::size_t pop_position = 0;

        for (const int value : pushed) {
            simulated_stack.push_back(value);
            while (pop_position < popped.size() && !simulated_stack.empty() && simulated_stack.back() == popped[pop_position]) {
                simulated_stack.pop_back();
                ++pop_position;
            }
        }

        return pop_position == popped.size();
    }
};
