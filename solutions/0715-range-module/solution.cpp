#include <algorithm>
#include <iterator>
#include <map>

class RangeModule {
public:
    RangeModule() = default;

    void addRange(int left, int right) {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (left, right) parameter order
        auto current = tracked_.lower_bound(left);
        if (current != tracked_.begin()) {
            const auto previous = std::prev(current);
            if (previous->second >= left) {
                left = previous->first;
                right = std::max(right, previous->second);
                current = tracked_.erase(previous);
            }
        }

        while (current != tracked_.end() && current->first <= right) {
            right = std::max(right, current->second);
            current = tracked_.erase(current);
        }

        tracked_.insert_or_assign(left, right);
    }

    [[nodiscard]] auto queryRange(int left, int right) const -> bool {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (left, right) parameter order
        auto current = tracked_.upper_bound(left);
        if (current == tracked_.begin()) {
            return false;
        }

        --current;
        return current->second >= right;
    }

    void removeRange(int left, int right) {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (left, right) parameter order
        auto current = tracked_.lower_bound(left);
        if (current != tracked_.begin()) {
            const auto previous = std::prev(current);
            if (previous->second > left) {
                const int previous_end = previous->second;
                previous->second = left;
                if (previous_end > right) {
                    tracked_.insert_or_assign(right, previous_end);
                    return;
                }
            }
        }

        current = tracked_.lower_bound(left);
        while (current != tracked_.end() && current->first < right) {
            if (current->second > right) {
                const int interval_end = current->second;
                tracked_.erase(current);
                tracked_.insert_or_assign(right, interval_end);
                return;
            }

            current = tracked_.erase(current);
        }
    }

private:
    std::map<int, int> tracked_;
};
