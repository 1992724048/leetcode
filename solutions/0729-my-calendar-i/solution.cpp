#include <iterator>
#include <map>

class MyCalendar {
public:
    auto book(int start_time, int end_time) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (startTime, endTime) parameter order
        const auto next = bookings_.lower_bound(start_time);
        if (next != bookings_.end() && next->first < end_time) {
            return false;
        }

        if (next != bookings_.begin()) {
            const auto previous = std::prev(next);
            if (previous->second > start_time) {
                return false;
            }
        }

        bookings_.emplace(start_time, end_time);
        return true;
    }

private:
    std::map<int, int> bookings_;
};
