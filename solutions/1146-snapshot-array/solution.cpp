#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
#include <utility>
#include <vector>

class SnapshotArray {
public:
    explicit SnapshotArray(int length) : history_(static_cast<std::size_t>(length)) {}

    auto set(int index, int val) -> void {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (index, val) parameter order
        history_[static_cast<std::size_t>(index)].emplace_back(snapshot_count_, val);
    }

    auto snap() -> int {
        return snapshot_count_++;
    }

    auto get(int index, int snap_id) -> int {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (index, snap_id) parameter order
        const auto& entries = history_[static_cast<std::size_t>(index)];
        const auto upper = std::ranges::upper_bound(entries, std::pair{snap_id, std::numeric_limits<int>::max()});
        if (upper == entries.begin()) {
            return 0;
        }

        return std::prev(upper)->second;
    }

private:
    std::vector<std::vector<std::pair<int, int>>> history_;
    int snapshot_count_ = 0;
};
