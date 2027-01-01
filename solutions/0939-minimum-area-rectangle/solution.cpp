#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <utility>
#include <vector>

class Solution {
public:
    auto minAreaRect(std::vector<std::vector<int>>& points) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::map<int, std::vector<int>> columns;
        for (const std::vector<int>& point : points) {
            columns[point[0]].push_back(point[1]);
        }

        std::vector<std::pair<int, std::vector<int>>> grouped;
        grouped.reserve(columns.size());
        for (auto& [column, rows] : columns) {
            std::ranges::sort(rows);
            grouped.emplace_back(column, std::move(rows));
        }

        int best = std::numeric_limits<int>::max();
        for (std::size_t left_column = 0; left_column < grouped.size(); ++left_column) {
            for (std::size_t right_column = left_column + 1; right_column < grouped.size(); ++right_column) {
                const std::vector<int>& left_rows = grouped[left_column].second;
                const std::vector<int>& right_rows = grouped[right_column].second;
                std::size_t left_index = 0;
                std::size_t right_index = 0;
                int previous_row = -1;
                bool has_previous = false;
                int min_height = std::numeric_limits<int>::max();

                while (left_index < left_rows.size() && right_index < right_rows.size()) {
                    if (left_rows[left_index] < right_rows[right_index]) {
                        ++left_index;
                    } else if (left_rows[left_index] > right_rows[right_index]) {
                        ++right_index;
                    } else {
                        const int common_row = left_rows[left_index];
                        if (has_previous) {
                            min_height = std::min(min_height, common_row - previous_row);
                        }
                        previous_row = common_row;
                        has_previous = true;
                        ++left_index;
                        ++right_index;
                    }
                }

                if (min_height == std::numeric_limits<int>::max()) {
                    continue;
                }

                const int width = grouped[right_column].first - grouped[left_column].first;
                best = std::min(best, width * min_height);
            }
        }

        if (best == std::numeric_limits<int>::max()) {
            return 0;
        }

        return best;
    }
};
