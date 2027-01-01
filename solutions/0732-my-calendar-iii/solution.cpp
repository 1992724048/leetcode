#include <algorithm>
#include <map>

class MyCalendarThree {
public:
    auto book(int start_time, int end_time) -> int {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (startTime, endTime) parameter order
        ++events_[start_time];
        --events_[end_time];

        int active = 0;
        int best = 0;
        for (const auto& entry : events_) {
            active += entry.second;
            best = std::max(best, active);
        }

        return best;
    }

private:
    std::map<int, int> events_;
};
