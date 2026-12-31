#include <iterator>
#include <map>
#include <vector>

class SummaryRanges {
public:
    SummaryRanges() = default;

    auto addNum(int value) -> void {
        auto next = intervals_.upper_bound(value);
        if (next != intervals_.begin()) {
            auto previous = std::prev(next);
            if (previous->second >= value) {
                return;
            }

            if (previous->second + 1 == value) {
                previous->second = value;
                if (next != intervals_.end() && next->first == value + 1) {
                    previous->second = next->second;
                    intervals_.erase(next);
                }

                return;
            }
        }

        if (next != intervals_.end() && next->first == value + 1) {
            const int range_end = next->second;
            intervals_.erase(next);
            intervals_.emplace(value, range_end);
            return;
        }

        intervals_.emplace(value, value);
    }

    auto getIntervals() -> std::vector<std::vector<int>> {
        std::vector<std::vector<int>> result;
        result.reserve(intervals_.size());
        for (const auto& [start, end] : intervals_) {
            result.push_back({start, end});
        }

        return result;
    }

private:
    std::map<int, int> intervals_;
};
