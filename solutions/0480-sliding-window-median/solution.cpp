#include <cstddef>
#include <cstdint>
#include <iterator>
#include <set>
#include <vector>

class Solution {
public:
    auto medianSlidingWindow(std::vector<int>& nums, int k) -> std::vector<double> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name k
        low_.clear();
        high_.clear();

        const int count = static_cast<int>(nums.size());
        const int window_count = (count - k) + 1;
        std::vector<double> medians;
        medians.reserve(static_cast<std::size_t>(window_count));

        for (int i = 0; i < count; ++i) {
            add_number(nums[static_cast<std::size_t>(i)]);
            if (i >= k) {
                remove_number(nums[static_cast<std::size_t>(i - k)]);
            }

            if (i >= k - 1) {
                medians.push_back(current_median(k));
            }
        }

        return medians;
    }

private:
    void add_number(int value) {
        if (low_.empty() || value <= *low_.rbegin()) {
            low_.insert(value);
        } else {
            high_.insert(value);
        }

        balance();
    }

    void remove_number(int value) {
        const auto lower = low_.find(value);
        if (lower != low_.end()) {
            low_.erase(lower);
        } else {
            const auto upper = high_.find(value);
            if (upper != high_.end()) {
                high_.erase(upper);
            }
        }

        balance();
    }

    void balance() {
        while (low_.size() > high_.size() + 1) {
            const auto moved = std::prev(low_.end());
            high_.insert(*moved);
            low_.erase(moved);
        }

        while (low_.size() < high_.size()) {
            const auto moved = high_.begin();
            low_.insert(*moved);
            high_.erase(moved);
        }
    }

    [[nodiscard]] auto current_median(int window_size) const -> double {
        constexpr int even_divisor = 2;

        if (window_size % even_divisor != 0) {
            return static_cast<double>(*low_.rbegin());
        }

        const std::int64_t left = *low_.rbegin();
        const std::int64_t right = *high_.begin();

        return static_cast<double>(left + right) / static_cast<double>(even_divisor);
    }

    std::multiset<int> low_;
    std::multiset<int> high_;
};
