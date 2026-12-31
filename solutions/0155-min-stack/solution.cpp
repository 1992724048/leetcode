#include <algorithm>
#include <vector>

class MinStack {
public:
    MinStack() = default;

    void push(int value) {
        values_.push_back(value);

        const int current_min = minimums_.empty() ? value : std::min(value, minimums_.back());
        minimums_.push_back(current_min);
    }

    void pop() {
        values_.pop_back();
        minimums_.pop_back();
    }

    auto top() -> int {
        return values_.back();
    }

    auto getMin() -> int {
        return minimums_.back();
    }

private:
    std::vector<int> values_;
    std::vector<int> minimums_;
};
