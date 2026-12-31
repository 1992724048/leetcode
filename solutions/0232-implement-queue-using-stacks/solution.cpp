#include <stack>

class MyQueue {
public:
    MyQueue() = default;

    auto push(int x) -> void {  // NOLINT(readability-identifier-length): LeetCode template fixes the parameter name
        input_.push(x);
    }

    auto pop() -> int {
        transfer_input();
        const int value = output_.top();
        output_.pop();
        return value;
    }

    auto peek() -> int {
        transfer_input();
        return output_.top();
    }

    auto empty() -> bool {
        return input_.empty() && output_.empty();
    }

private:
    auto transfer_input() -> void {
        if (!output_.empty()) {
            return;
        }

        while (!input_.empty()) {
            output_.push(input_.top());
            input_.pop();
        }
    }

    std::stack<int> input_;
    std::stack<int> output_;
};
