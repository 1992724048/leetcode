#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>

class ZeroEvenOdd {
private:
    enum class Turn : std::uint8_t {
        Zero,
        Even,
        Odd,
    };

public:
    explicit ZeroEvenOdd(int n) : n_(n) {}

    void zero(std::function<void(int)> print_number) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        for (int next = 1; next <= n_; ++next) {
            std::unique_lock<std::mutex> lock(mutex_);
            condition_.wait(lock, [this]() -> bool { return turn_ == Turn::Zero; });
            print_number(0);
            turn_ = next % 2 == 0 ? Turn::Even : Turn::Odd;
            condition_.notify_all();
        }
    }

    void even(std::function<void(int)> print_number) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        for (int value = 2; value <= n_; value += 2) {
            std::unique_lock<std::mutex> lock(mutex_);
            condition_.wait(lock, [this]() -> bool { return turn_ == Turn::Even; });
            print_number(value);
            turn_ = Turn::Zero;
            condition_.notify_all();
        }
    }

    void odd(std::function<void(int)> print_number) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        for (int value = 1; value <= n_; value += 2) {
            std::unique_lock<std::mutex> lock(mutex_);
            condition_.wait(lock, [this]() -> bool { return turn_ == Turn::Odd; });
            print_number(value);
            turn_ = Turn::Zero;
            condition_.notify_all();
        }
    }

private:
    int n_;
    std::mutex mutex_;
    std::condition_variable condition_;
    Turn turn_ = Turn::Zero;
};
