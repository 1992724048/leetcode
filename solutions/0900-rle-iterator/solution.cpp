#include <cstddef>
#include <cstdint>
#include <vector>

class RLEIterator {
public:
    explicit RLEIterator(std::vector<int>& encoding) : encoding_(encoding) {}

    auto next(int n) -> int {  // NOLINT(readability-identifier-length): LeetCode template fixes the parameter name
        std::int64_t remaining = n;
        while (cursor_ + 1 < encoding_.size()) {
            const std::int64_t available = static_cast<std::int64_t>(encoding_[cursor_]) - consumed_;
            if (remaining <= available) {
                consumed_ += remaining;
                return encoding_[cursor_ + 1];
            }

            remaining -= available;
            consumed_ = 0;
            cursor_ += 2;
        }

        return -1;
    }

private:
    std::vector<int> encoding_;
    std::size_t cursor_ = 0;
    std::int64_t consumed_ = 0;
};
