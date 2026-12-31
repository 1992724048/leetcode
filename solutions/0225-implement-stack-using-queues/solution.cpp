#include <queue>
#include <utility>

class MyStack {
public:
    MyStack() = default;

    auto push(int x) -> void {  // NOLINT(readability-identifier-length): LeetCode template fixes the parameter name
        backup_.push(x);

        while (!primary_.empty()) {
            backup_.push(primary_.front());
            primary_.pop();
        }

        std::swap(primary_, backup_);
    }

    auto pop() -> int {
        const int value = primary_.front();
        primary_.pop();
        return value;
    }

    auto top() -> int {
        return primary_.front();
    }

    auto empty() -> bool {
        return primary_.empty();
    }

private:
    std::queue<int> primary_;
    std::queue<int> backup_;
};
