#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto gridIllumination(int n, std::vector<std::vector<int>>& lamps, std::vector<std::vector<int>>& queries) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these parameter names and order
        constexpr unsigned int kCellColumnBits = 32U;
        std::unordered_set<std::uint64_t> active_lamps;
        active_lamps.reserve((lamps.size() * 2) + 1);
        std::unordered_map<std::int64_t, int> row_counts;
        std::unordered_map<std::int64_t, int> column_counts;
        std::unordered_map<std::int64_t, int> diagonal_counts;
        std::unordered_map<std::int64_t, int> anti_diagonal_counts;
        row_counts.reserve((lamps.size() * 2) + 1);
        column_counts.reserve((lamps.size() * 2) + 1);
        diagonal_counts.reserve((lamps.size() * 2) + 1);
        anti_diagonal_counts.reserve((lamps.size() * 2) + 1);

        const auto encode_cell = [](std::int64_t row, std::int64_t column) -> std::uint64_t {
            return (static_cast<std::uint64_t>(row) << kCellColumnBits) | static_cast<std::uint64_t>(column);
        };

        for (const auto& lamp : lamps) {
            const std::int64_t row = lamp[0];
            const std::int64_t column = lamp[1];
            if (!active_lamps.insert(encode_cell(row, column)).second) {
                continue;
            }

            ++row_counts[row];
            ++column_counts[column];
            ++diagonal_counts[row - column];
            ++anti_diagonal_counts[row + column];
        }

        std::vector<int> answer;
        answer.reserve(queries.size());

        for (const auto& query : queries) {
            const std::int64_t row = query[0];
            const std::int64_t column = query[1];
            const bool is_illuminated = row_counts[row] > 0 || column_counts[column] > 0 || diagonal_counts[row - column] > 0 || anti_diagonal_counts[row + column] > 0;
            answer.push_back(is_illuminated ? 1 : 0);

            for (std::int64_t row_offset = -1; row_offset <= 1; ++row_offset) {
                for (std::int64_t column_offset = -1; column_offset <= 1; ++column_offset) {
                    const std::int64_t near_row = row + row_offset;
                    const std::int64_t near_column = column + column_offset;
                    if (near_row < 0 || near_row >= n || near_column < 0 || near_column >= n) {
                        continue;
                    }
                    if (active_lamps.erase(encode_cell(near_row, near_column)) == 0) {
                        continue;
                    }

                    --row_counts[near_row];
                    --column_counts[near_column];
                    --diagonal_counts[near_row - near_column];
                    --anti_diagonal_counts[near_row + near_column];
                }
            }
        }

        return answer;
    }
};
