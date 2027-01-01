#include <condition_variable>
#include <functional>
#include <mutex>

class Foo {
public:
    Foo() = default;

    void first(std::function<void()> print_first) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        print_first();
        {
            const std::scoped_lock guard(mutex_);
            stage_ = 1;
        }
        condition_.notify_all();
    }

    void second(std::function<void()> print_second) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        {
            std::unique_lock<std::mutex> lock(mutex_);
            condition_.wait(lock, [this]() -> bool { return stage_ >= 1; });
        }
        print_second();
        {
            const std::scoped_lock guard(mutex_);
            stage_ = 2;
        }
        condition_.notify_all();
    }

    void third(std::function<void()> print_third) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        {
            std::unique_lock<std::mutex> lock(mutex_);
            condition_.wait(lock, [this]() -> bool { return stage_ >= 2; });
        }
        print_third();
    }

private:
    std::mutex mutex_;
    std::condition_variable condition_;
    int stage_ = 0;
};
