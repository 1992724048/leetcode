#include <algorithm>
#include <map>

class MyCalendarTwo {
public:
    auto book(int start_time, int end_time) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (startTime, endTime) parameter order
        ++events_[start_time];
        --events_[end_time];
        if (max_overlap() >= 3) {
            rollback(start_time, end_time);
            return false;
        }

        return true;
    }

private:
    [[nodiscard]] auto max_overlap() const -> int {
        int active = 0;
        int best = 0;
        for (const auto& entry : events_) {
            active += entry.second;
            best = std::max(best, active);
        }

        return best;
    }

    void rollback(int start_time, int end_time) {
        --events_[start_time];
        ++events_[end_time];
        if (events_[start_time] == 0) {
            events_.erase(start_time);
        }

        if (events_[end_time] == 0) {
            events_.erase(end_time);
        }
    }

    std::map<int, int> events_;
};
