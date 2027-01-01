#include <condition_variable>
#include <functional>
#include <mutex>

class H2O {
public:
    H2O() = default;

    void hydrogen(std::function<void()> release_hydrogen) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        std::unique_lock<std::mutex> lock(mutex_);
        condition_.wait(lock, [this]() -> bool { return hydrogen_count_ < 2; });
        release_hydrogen();
        ++hydrogen_count_;
        reset_molecule_if_complete();
        condition_.notify_all();
    }

    void oxygen(std::function<void()> release_oxygen) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value std::function parameter
        std::unique_lock<std::mutex> lock(mutex_);
        condition_.wait(lock, [this]() -> bool { return oxygen_count_ < 1; });
        release_oxygen();
        oxygen_count_ = 1;
        reset_molecule_if_complete();
        condition_.notify_all();
    }

private:
    void reset_molecule_if_complete() {
        if (hydrogen_count_ == 2 && oxygen_count_ == 1) {
            hydrogen_count_ = 0;
            oxygen_count_ = 0;
        }
    }

    std::mutex mutex_;
    std::condition_variable condition_;
    int hydrogen_count_ = 0;
    int oxygen_count_ = 0;
};
