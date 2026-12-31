#include <algorithm>
#include <array>
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

namespace {

constexpr int kMaxCoordinate = 10000;
constexpr int kEmptyEnd = -1;

}  // namespace

class Solution {
public:
    auto merge(std::vector<std::vector<int>>& intervals) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        // 约束保证 0 <= start <= end <= 10000：按起点记录最大终点即可免排序扫描
        std::array<int, kMaxCoordinate + 1> best_end_storage;
        best_end_storage.fill(kEmptyEnd);
        std::span<int> best_end_by_start(best_end_storage);

        int min_start = kMaxCoordinate;
        int max_start = 0;
        for (const auto& interval : intervals) {
            const int start = interval[0];
            const int end = interval[1];
            const auto index = static_cast<std::size_t>(start);
            best_end_by_start[index] = std::max(best_end_by_start[index], end);
            min_start = std::min(min_start, start);
            max_start = std::max(max_start, start);
        }

        std::size_t merged_count = 0;
        int current_start = 0;
        int current_end = 0;
        bool has_current = false;

        const auto emit_current = [&]() -> void {  // NOLINT(readability-redundant-lambda-parameter-list): MSVC C++20 requires a parameter list before a trailing return type
            auto& slot = intervals[merged_count];
            slot[0] = current_start;
            slot[1] = current_end;
            ++merged_count;
        };

        for (int start = min_start; start <= max_start; ++start) {
            const int end = best_end_by_start[static_cast<std::size_t>(start)];
            if (end == kEmptyEnd) {
                continue;
            }
            if (!has_current) {
                current_start = start;
                current_end = end;
                has_current = true;
                continue;
            }
            if (start <= current_end) {
                current_end = std::max(current_end, end);
                continue;
            }

            emit_current();
            current_start = start;
            current_end = end;
        }

        if (has_current) {
            emit_current();
        }

        if (merged_count == intervals.size()) {
            return std::move(intervals);
        }

        std::vector<std::vector<int>> merged;
        merged.reserve(merged_count);
        for (std::size_t i = 0; i < merged_count; ++i) {
            merged.push_back(std::move(intervals[i]));
        }

        return merged;
    }
};
