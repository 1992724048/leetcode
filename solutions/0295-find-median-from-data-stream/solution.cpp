#include <functional>
#include <queue>
#include <vector>

namespace {

constexpr double average_divisor = 2.0;

}  // namespace

class MedianFinder {
public:
    MedianFinder() = default;

    void addNum(int num) {
        if (lower_.empty() || num <= lower_.top()) {
            lower_.push(num);
        } else {
            upper_.push(num);
        }

        if (lower_.size() > upper_.size() + 1) {
            upper_.push(lower_.top());
            lower_.pop();
        } else if (lower_.size() < upper_.size()) {
            lower_.push(upper_.top());
            upper_.pop();
        }
    }

    auto findMedian() -> double {
        if (lower_.size() > upper_.size()) {
            return static_cast<double>(lower_.top());
        }

        return (static_cast<double>(lower_.top()) + static_cast<double>(upper_.top())) / average_divisor;
    }

private:
    std::priority_queue<int> lower_;
    std::priority_queue<int, std::vector<int>, std::greater<>> upper_;
};
