#include <algorithm>
#include <cstddef>
#include <iterator>
#include <queue>
#include <set>
#include <vector>

class ExamRoom {
public:
    explicit ExamRoom(int seat_count) : seat_count_(seat_count) {  // NOLINT(readability-identifier-length): LeetCode template fixes the constructor parameter name
        push_interval(-1, seat_count_);
    }

    auto seat() -> int {
        while (true) {
            const Segment segment = segments_.top();
            segments_.pop();
            if (successor_of(segment.left) != segment.right) {
                continue;
            }

            occupied_.insert(segment.seat);
            push_interval(segment.left, segment.seat);
            push_interval(segment.seat, segment.right);
            return segment.seat;
        }
    }

    auto leave(int seat_index) -> void {
        occupied_.erase(seat_index);
        const auto next = occupied_.lower_bound(seat_index);
        const int right = (next == occupied_.end()) ? seat_count_ : *next;
        const int left = (next == occupied_.begin()) ? -1 : *std::prev(next);
        push_interval(left, right);
    }

private:
    struct Segment {
        int left;
        int right;
        int seat;
        int distance;
    };

    struct SegmentOrder {
        auto operator()(const Segment& first, const Segment& second) const -> bool {
            if (first.distance != second.distance) {
                return first.distance < second.distance;
            }
            return first.seat > second.seat;
        }
    };

    [[nodiscard]] auto successor_of(int left) const -> int {
        if (left == -1) {
            return occupied_.empty() ? seat_count_ : *occupied_.begin();
        }
        const auto current = occupied_.find(left);
        if (current == occupied_.end()) {
            return -2;
        }
        const auto next = std::next(current);
        return next == occupied_.end() ? seat_count_ : *next;
    }

    auto push_interval(int left, int right) -> void {
        int chosen = 0;
        int distance = 0;
        if (left == -1) {
            if (right == 0) {
                return;
            }
            chosen = 0;
            distance = right;
        } else if (right == seat_count_) {
            if (left == seat_count_ - 1) {
                return;
            }
            chosen = seat_count_ - 1;
            distance = chosen - left;
        } else {
            if (right - left <= 1) {
                return;
            }
            chosen = left + ((right - left) / 2);
            distance = std::min(chosen - left, right - chosen);
        }

        segments_.push(Segment{.left = left, .right = right, .seat = chosen, .distance = distance});
    }

    int seat_count_;
    std::set<int> occupied_;
    std::priority_queue<Segment, std::vector<Segment>, SegmentOrder> segments_;
};
