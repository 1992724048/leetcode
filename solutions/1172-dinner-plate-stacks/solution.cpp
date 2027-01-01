#include <cstddef>
#include <set>
#include <vector>

class DinnerPlates {
public:
    explicit DinnerPlates(int capacity) : capacity_(capacity) {}

    void push(int val) {
        std::size_t index = 0;
        if (non_full_.empty()) {
            index = stacks_.size();
            stacks_.emplace_back();
        } else {
            index = static_cast<std::size_t>(*non_full_.begin());
        }

        stacks_[index].push_back(val);
        non_empty_.insert(static_cast<int>(index));
        if (stacks_[index].size() == static_cast<std::size_t>(capacity_)) {
            non_full_.erase(static_cast<int>(index));
        } else {
            non_full_.insert(static_cast<int>(index));
        }
    }

    auto pop() -> int {
        if (non_empty_.empty()) {
            return -1;
        }
        return pop_from(*non_empty_.rbegin());
    }

    auto popAtStack(int index) -> int {
        if (index < 0 || static_cast<std::size_t>(index) >= stacks_.size()
            || stacks_[static_cast<std::size_t>(index)].empty()) {
            return -1;
        }
        return pop_from(index);
    }

private:
    auto pop_from(int index) -> int {
        auto& stack = stacks_[static_cast<std::size_t>(index)];
        const int value = stack.back();
        stack.pop_back();

        non_full_.insert(index);
        if (stack.empty()) {
            non_empty_.erase(index);
        }
        return value;
    }

    int capacity_;
    std::vector<std::vector<int>> stacks_;
    std::set<int> non_full_;
    std::set<int> non_empty_;
};
