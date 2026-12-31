#include <algorithm>
#include <array>
#include <cstddef>

class MinStack {  // NOLINT(cppcoreguidelines-pro-type-member-init): 定长数组只按 size_ 前缀写入，构造时无需清零
public:
    MinStack() = default;

    void push(int value) {
        if (size_ >= max_entries) {
            return;
        }

        const int current_min = size_ == 0 ? value : std::min(value, slot(size_ - 1).min);
        slot(size_) = Entry{.value = value, .min = current_min};
        ++size_;
    }

    void pop() {
        --size_;
    }

    auto top() -> int {
        return slot(size_ - 1).value;
    }

    auto getMin() -> int {
        return slot(size_ - 1).min;
    }

private:
    struct Entry {
        int value;
        int min;
    };

    // 题目约束最多 3 * 10^4 次调用，push 次数不超过该上限
    static constexpr std::ptrdiff_t max_entries = 30000;

    auto slot(const std::ptrdiff_t index) -> Entry& {
        return *(entries_.begin() + index);
    }

    std::array<Entry, static_cast<std::size_t>(max_entries)> entries_;
    std::ptrdiff_t size_ = 0;
};
