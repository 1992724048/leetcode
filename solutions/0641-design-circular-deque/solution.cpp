#include <cstddef>
#include <vector>

class MyCircularDeque {
public:
    explicit MyCircularDeque(int capacity) : buffer_(static_cast<std::size_t>(capacity)) {}

    auto insertFront(int value) -> bool {
        if (isFull()) {
            return false;
        }

        head_ = (head_ + buffer_.size() - 1) % buffer_.size();
        buffer_[head_] = value;
        ++count_;

        return true;
    }

    auto insertLast(int value) -> bool {
        if (isFull()) {
            return false;
        }

        const std::size_t tail = (head_ + count_) % buffer_.size();
        buffer_[tail] = value;
        ++count_;

        return true;
    }

    auto deleteFront() -> bool {
        if (isEmpty()) {
            return false;
        }

        head_ = (head_ + 1) % buffer_.size();
        --count_;

        return true;
    }

    auto deleteLast() -> bool {
        if (isEmpty()) {
            return false;
        }

        --count_;

        return true;
    }

    auto getFront() -> int {
        if (isEmpty()) {
            return -1;
        }

        return buffer_[head_];
    }

    auto getRear() -> int {
        if (isEmpty()) {
            return -1;
        }

        const std::size_t tail = (head_ + count_ - 1) % buffer_.size();
        return buffer_[tail];
    }

    [[nodiscard]] auto isEmpty() const -> bool {
        return count_ == 0;
    }

    [[nodiscard]] auto isFull() const -> bool {
        return count_ == buffer_.size();
    }

private:
    std::vector<int> buffer_;
    std::size_t head_ = 0;
    std::size_t count_ = 0;
};
