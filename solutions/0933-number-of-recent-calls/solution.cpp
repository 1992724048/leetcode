#include <cstddef>
#include <queue>

class RecentCounter {
public:
    RecentCounter() = default;

    auto ping(int time) -> int {
        constexpr int kWindowMilliseconds = 3000;

        calls_.push(time);
        while (calls_.front() < time - kWindowMilliseconds) {
            calls_.pop();
        }

        return static_cast<int>(calls_.size());
    }

private:
    std::queue<int> calls_;
};
