#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>

namespace {

constexpr std::size_t kMaxCount = 16;
constexpr std::uint32_t kBitsPerWord = 64U;
constexpr std::uint32_t kWordShift = 6U;
constexpr std::uint32_t kWordMask = kBitsPerWord - 1U;
constexpr std::size_t kFailedWordCount = (std::size_t{1} << kMaxCount) / kBitsPerWord;

struct SearchState {
    std::uint32_t mask;
    int current_sum;
};

class PartitionSearch {
public:
    PartitionSearch(std::vector<int> sorted_values, int target)
        : values_(std::move(sorted_values)),
          target_(target),
          count_(static_cast<std::uint32_t>(values_.size())),
          full_mask_((std::uint32_t{1} << count_) - 1U) {
        const std::size_t word_count = (static_cast<std::size_t>(full_mask_) >> kWordShift) + 1U;
        std::fill_n(failed_.data(), word_count, std::uint64_t{0});
    }

    auto run() -> bool {
        return dfs(SearchState{.mask = 0U, .current_sum = 0});
    }

private:
    [[nodiscard]] auto is_failed(std::uint32_t mask) const -> bool {
        const std::uint32_t word = mask >> kWordShift;
        return (failed_.at(word) & (std::uint64_t{1} << (mask & kWordMask))) != 0U;
    }

    auto mark_failed(std::uint32_t mask) -> void {
        const std::uint32_t word = mask >> kWordShift;
        failed_.at(word) |= std::uint64_t{1} << (mask & kWordMask);
    }

    auto dfs(SearchState state) -> bool {
        if (state.mask == full_mask_) {
            return true;
        }
        if (is_failed(state.mask)) {
            return false;
        }

        int previous = -1;
        for (std::uint32_t index = 0; index < count_; ++index) {
            const std::uint32_t bit = std::uint32_t{1} << index;
            if ((state.mask & bit) != 0U) {
                continue;
            }

            const int value = values_[static_cast<std::size_t>(index)];
            if (value == previous) {
                continue;
            }
            previous = value;

            const int next_sum = state.current_sum + value;
            if (next_sum > target_) {
                continue;
            }

            const int remainder = next_sum == target_ ? 0 : next_sum;
            if (dfs(SearchState{.mask = state.mask | bit, .current_sum = remainder})) {
                return true;
            }
            if (state.current_sum == 0) {
                break;
            }
        }

        mark_failed(state.mask);
        return false;
    }

    std::vector<int> values_;
    int target_;
    std::uint32_t count_;
    std::uint32_t full_mask_;
    std::array<std::uint64_t, kFailedWordCount> failed_;
};

}  // namespace

class Solution {
public:
    auto canPartitionKSubsets(std::vector<int>& nums, int k) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name k
        const int count = static_cast<int>(nums.size());
        if (k <= 0 || count == 0 || k > count) {
            return false;
        }

        const int total = std::accumulate(nums.begin(), nums.end(), 0);
        if (total % k != 0) {
            return false;
        }

        const int target = total / k;
        if (target <= 0) {
            return false;
        }

        std::vector<int> sorted = nums;
        std::ranges::sort(sorted, std::greater<int>{});
        if (sorted[0] > target) {
            return false;
        }
        if (k == 1 || k == count) {
            return true;
        }

        PartitionSearch search(std::move(sorted), target);
        return search.run();
    }
};
