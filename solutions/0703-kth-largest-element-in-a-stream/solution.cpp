#include <cstddef>
#include <functional>
#include <queue>
#include <vector>

class KthLargest {
    using MinHeap = std::priority_queue<int, std::vector<int>, std::greater<>>;

public:
    KthLargest(int k, std::vector<int>& nums) : limit_(static_cast<std::size_t>(k)) {  // NOLINT(readability-identifier-length): LeetCode template fixes the parameter name k
        for (const int value : nums) {
            insert(value);
        }
    }

    auto add(int val) -> int {
        insert(val);
        return min_heap_.top();
    }

private:
    void insert(int value) {
        if (min_heap_.size() < limit_) {
            min_heap_.push(value);
            return;
        }

        if (value > min_heap_.top()) {
            min_heap_.pop();
            min_heap_.push(value);
        }
    }

    std::size_t limit_;
    MinHeap min_heap_;
};
