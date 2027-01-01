#include <array>
#include <cstddef>
#include <utility>
#include <vector>

namespace {

struct VirusDirection {
    int row_offset;
    int column_offset;
};

constexpr std::array<VirusDirection, 4> virus_directions{
    VirusDirection{.row_offset = -1, .column_offset = 0},
    VirusDirection{.row_offset = 1, .column_offset = 0},
    VirusDirection{.row_offset = 0, .column_offset = -1},
    VirusDirection{.row_offset = 0, .column_offset = 1},
};

struct VirusRegion {
    std::vector<std::pair<int, int>> cells;
    std::vector<std::pair<int, int>> threatened;
    int wall_count = 0;
};

auto collect_region(const std::vector<std::vector<int>>& grid, std::pair<int, int> start, int region_id, std::vector<std::vector<bool>>& visited, std::vector<std::vector<int>>& threat_owner) -> VirusRegion {
    const int row_count = static_cast<int>(grid.size());
    const int column_count = static_cast<int>(grid.front().size());
    VirusRegion region;
    std::vector<std::pair<int, int>> pending;
    pending.emplace_back(start);
    visited[static_cast<std::size_t>(start.first)][static_cast<std::size_t>(start.second)] = true;

    for (std::size_t head = 0; head < pending.size(); ++head) {
        const auto [row, column] = pending[head];
        region.cells.emplace_back(row, column);
        for (const VirusDirection& direction : virus_directions) {
            const int next_row = row + direction.row_offset;
            const int next_column = column + direction.column_offset;
            if (next_row < 0 || next_row >= row_count || next_column < 0 || next_column >= column_count) {
                continue;
            }

            const auto next_row_index = static_cast<std::size_t>(next_row);
            const auto next_column_index = static_cast<std::size_t>(next_column);
            const int cell = grid[next_row_index][next_column_index];
            if (cell == 1 && !visited[next_row_index][next_column_index]) {
                visited[next_row_index][next_column_index] = true;
                pending.emplace_back(next_row, next_column);
            } else if (cell == 0) {
                ++region.wall_count;
                if (threat_owner[next_row_index][next_column_index] != region_id) {
                    threat_owner[next_row_index][next_column_index] = region_id;
                    region.threatened.emplace_back(next_row, next_column);
                }
            }
        }
    }

    return region;
}

auto collect_regions(const std::vector<std::vector<int>>& grid) -> std::vector<VirusRegion> {
    const int row_count = static_cast<int>(grid.size());
    const int column_count = static_cast<int>(grid.front().size());
    const auto row_capacity = static_cast<std::size_t>(row_count);
    const auto column_capacity = static_cast<std::size_t>(column_count);
    std::vector<std::vector<bool>> visited(row_capacity, std::vector<bool>(column_capacity, false));
    std::vector<std::vector<int>> threat_owner(row_capacity, std::vector<int>(column_capacity, -1));
    std::vector<VirusRegion> regions;

    for (int start_row = 0; start_row < row_count; ++start_row) {
        for (int start_column = 0; start_column < column_count; ++start_column) {
            const auto row_index = static_cast<std::size_t>(start_row);
            const auto column_index = static_cast<std::size_t>(start_column);
            if (grid[row_index][column_index] != 1 || visited[row_index][column_index]) {
                continue;
            }

            const int region_id = static_cast<int>(regions.size());
            regions.push_back(collect_region(grid, {start_row, start_column}, region_id, visited, threat_owner));
        }
    }

    return regions;
}

auto choose_region(const std::vector<VirusRegion>& regions) -> std::size_t {
    std::size_t chosen = regions.size();
    for (std::size_t index = 0; index < regions.size(); ++index) {
        if (regions[index].threatened.empty()) {
            continue;
        }

        if (chosen == regions.size() || regions[index].threatened.size() > regions[chosen].threatened.size()) {
            chosen = index;
        }
    }

    return chosen;
}

auto spread_from_other_regions(std::vector<std::vector<int>>& grid, const std::vector<VirusRegion>& regions, std::size_t chosen) -> void {
    for (std::size_t index = 0; index < regions.size(); ++index) {
        if (index == chosen) {
            continue;
        }

        for (const auto& [row, column] : regions[index].threatened) {
            grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)] = 1;
        }
    }
}

}  // namespace

class Solution {
public:
    auto containVirus(std::vector<std::vector<int>>& isInfected) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int total_walls = 0;

        while (true) {
            const std::vector<VirusRegion> regions = collect_regions(isInfected);
            const std::size_t chosen = choose_region(regions);
            if (chosen == regions.size()) {
                break;
            }

            total_walls += regions[chosen].wall_count;
            for (const auto& [row, column] : regions[chosen].cells) {
                isInfected[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)] = 2;
            }
            spread_from_other_regions(isInfected, regions, chosen);
        }

        return total_walls;
    }
};
