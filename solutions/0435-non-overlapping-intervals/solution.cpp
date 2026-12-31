#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <vector>

namespace {

constexpr int k_min_coord = -50000;
constexpr int k_max_coord = 50000;
constexpr int k_empty_start = std::numeric_limits<int>::min();
constexpr int k_coord_span = k_max_coord - k_min_coord + 1;
constexpr std::size_t k_bucket_count = static_cast<std::size_t>(k_coord_span);

auto erase_overlap_intervals_generic(std::vector<std::vector<int>>& intervals) -> int {
    const auto by_end = [](const std::vector<int>& interval) -> int {
        return interval[1];
    };
    std::ranges::sort(intervals, std::less<>{}, by_end);

    int last_end = k_empty_start;
    std::size_t kept = 0;

    for (const std::vector<int>& interval : intervals) {
        if (interval[0] >= last_end) {
            last_end = interval[1];
            ++kept;
        }
    }

    return static_cast<int>(intervals.size() - kept);
}

}  // namespace

class Solution {
public:
    auto eraseOverlapIntervals(std::vector<std::vector<int>>& intervals) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (intervals.size() <= 1) {
            return 0;
        }

        static thread_local std::vector<int> max_start_by_end(k_bucket_count, k_empty_start);
        std::ranges::fill(max_start_by_end, k_empty_start);

        int first_bucket = static_cast<int>(k_bucket_count);
        int last_bucket = -1;

        for (const std::vector<int>& interval : intervals) {
            const int start = interval[0];
            const int end = interval[1];
            if (start < k_min_coord || end > k_max_coord || start >= end) {
                return erase_overlap_intervals_generic(intervals);
            }

            const int bucket = end - k_min_coord;
            int& slot = max_start_by_end[static_cast<std::size_t>(bucket)];
            slot = std::max(slot, start);
            first_bucket = std::min(first_bucket, bucket);
            last_bucket = std::max(last_bucket, bucket);
        }

        int last_end = k_min_coord;
        int kept = 0;

        for (int bucket = first_bucket; bucket <= last_bucket; ++bucket) {
            const int max_start = max_start_by_end[static_cast<std::size_t>(bucket)];
            const bool take = max_start >= last_end;
            last_end = take ? bucket + k_min_coord : last_end;
            kept += take ? 1 : 0;
        }

        return static_cast<int>(intervals.size()) - kept;
    }
};
