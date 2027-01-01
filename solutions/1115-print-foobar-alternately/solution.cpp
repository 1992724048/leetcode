#include <condition_variable>
#include <functional>
#include <mutex>

class FooBar {
public:
    explicit FooBar(int n) : n_(n) {}

    void foo(std::function<void()> print_foo) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        for (int index = 0; index < n_; ++index) {
            std::unique_lock<std::mutex> lock(mutex_);
            condition_.wait(lock, [this]() -> bool { return foo_turn_; });
            print_foo();
            foo_turn_ = false;
            condition_.notify_all();
        }
    }

    void bar(std::function<void()> print_bar) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        for (int index = 0; index < n_; ++index) {
            std::unique_lock<std::mutex> lock(mutex_);
            condition_.wait(lock, [this]() -> bool { return !foo_turn_; });
            print_bar();
            foo_turn_ = true;
            condition_.notify_all();
        }
    }

private:
    int n_;
    std::mutex mutex_;
    std::condition_variable condition_;
    bool foo_turn_ = true;
};
