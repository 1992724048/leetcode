#include <algorithm>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <set>
#include <vector>

namespace {

struct SweepEvent {
    std::int64_t position;
    std::int64_t height;
    bool is_start;

    auto operator<=>(const SweepEvent& other) const -> std::strong_ordering {
        if (position != other.position) {
            return position <=> other.position;
        }

        const int start_rank = is_start ? 0 : 1;
        const int other_start_rank = other.is_start ? 0 : 1;
        if (start_rank != other_start_rank) {
            return start_rank <=> other_start_rank;
        }

        return is_start ? other.height <=> height : height <=> other.height;
    }

    auto operator==(const SweepEvent& other) const -> bool = default;
};

auto make_events(const std::vector<std::vector<int>>& buildings) -> std::vector<SweepEvent> {
    std::vector<SweepEvent> events;
    events.reserve(buildings.size() * 2);

    for (const std::vector<int>& building : buildings) {
        const auto left = static_cast<std::int64_t>(building[0]);
        const auto right = static_cast<std::int64_t>(building[1]);
        const auto height = static_cast<std::int64_t>(building[2]);

        events.push_back(SweepEvent{.position = left, .height = height, .is_start = true});
        events.push_back(SweepEvent{.position = right, .height = height, .is_start = false});
    }

    std::ranges::sort(events);
    return events;
}

}  // namespace

class Solution {
public:
    auto getSkyline(std::vector<std::vector<int>>& buildings) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::vector<SweepEvent> events = make_events(buildings);

        std::multiset<std::int64_t> active_heights;
        active_heights.insert(0);

        std::vector<std::vector<int>> skyline;
        std::size_t index = 0;
        while (index < events.size()) {
            const std::int64_t position = events[index].position;
            const std::int64_t previous_top = *active_heights.rbegin();

            while (index < events.size() && events[index].position == position) {
                const SweepEvent& event = events[index];
                if (event.is_start) {
                    active_heights.insert(event.height);
                } else {
                    const auto found = active_heights.find(event.height);
                    if (found != active_heights.end()) {
                        active_heights.erase(found);
                    }
                }

                ++index;
            }

            const std::int64_t current_top = *active_heights.rbegin();
            if (current_top != previous_top) {
                skyline.push_back({static_cast<int>(position), static_cast<int>(current_top)});
            }
        }

        return skyline;
    }
};
