#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <ranges>
#include <vector>

namespace {

constexpr unsigned kListBits = 32U;
constexpr std::uint64_t kListMask = (std::uint64_t{1} << kListBits) - 1;
// Counting sort only pays off while the value span stays proportional to the element count.
constexpr std::int64_t kCountingSpanRatio = 4;

struct ValueRange {
    int left;
    int right;
};

auto value_offset(const int value, const int min_value) -> std::size_t {
    return static_cast<std::size_t>(static_cast<std::int64_t>(value) - static_cast<std::int64_t>(min_value));
}

auto pack_element(const std::size_t offset, const std::size_t list_index) -> std::uint64_t {
    return (static_cast<std::uint64_t>(offset) << kListBits) | static_cast<std::uint64_t>(list_index);
}

auto unpack_value(const std::uint64_t packed, const int min_value) -> int {  // NOLINT(bugprone-easily-swappable-parameters): packed element and range origin are positional arguments
    const auto offset = static_cast<std::int64_t>(packed >> kListBits);
    return static_cast<int>(static_cast<std::int64_t>(min_value) + offset);
}

auto unpack_list(const std::uint64_t packed) -> std::size_t {
    return static_cast<std::size_t>(packed & kListMask);
}

auto collect_counting_sorted(const std::vector<std::vector<int>>& nums, const int min_value, const int max_value, const std::size_t total) -> std::vector<std::uint64_t> {  // NOLINT(bugprone-easily-swappable-parameters): bounds and element count are positional arguments from the caller's pre-scan
    const auto span = static_cast<std::size_t>(static_cast<std::int64_t>(max_value) - static_cast<std::int64_t>(min_value) + 1);
    std::vector<std::uint32_t> bucket_ends(span, 0);

    for (const auto& list : nums) {
        for (const int value : list) {
            ++bucket_ends[value_offset(value, min_value)];
        }
    }

    std::uint32_t running = 0;
    for (std::uint32_t& bucket_end : bucket_ends) {
        running += bucket_end;
        bucket_end = running;
    }

    std::vector<std::uint64_t> elements(total);
    for (std::size_t list_index = 0; list_index < nums.size(); ++list_index) {
        for (const int value : nums[list_index]) {
            const std::size_t offset = value_offset(value, min_value);
            elements[--bucket_ends[offset]] = pack_element(offset, list_index);
        }
    }
    return elements;
}

auto collect_compare_sorted(const std::vector<std::vector<int>>& nums, const int min_value, const std::size_t total) -> std::vector<std::uint64_t> {  // NOLINT(bugprone-easily-swappable-parameters): range origin and element count are positional arguments from the caller's pre-scan
    std::vector<std::uint64_t> elements;
    elements.reserve(total);
    for (std::size_t list_index = 0; list_index < nums.size(); ++list_index) {
        for (const int value : nums[list_index]) {
            elements.push_back(pack_element(value_offset(value, min_value), list_index));
        }
    }
    std::ranges::sort(elements);
    return elements;
}

auto find_smallest_range(const std::vector<std::uint64_t>& elements, const std::size_t list_count, const int min_value) -> ValueRange {  // NOLINT(bugprone-easily-swappable-parameters): list count and range origin are positional arguments
    std::vector<std::size_t> window_counts(list_count, 0);
    std::size_t covered = 0;
    std::size_t left = 0;
    std::int64_t best_width = std::numeric_limits<std::int64_t>::max();
    ValueRange best{.left = 0, .right = 0};

    for (std::size_t right = 0; right < elements.size(); ++right) {
        const std::size_t right_list = unpack_list(elements[right]);
        if (window_counts[right_list] == 0) {
            ++covered;
        }
        ++window_counts[right_list];
        if (covered != list_count) {
            continue;
        }

        while (true) {
            const std::size_t left_list = unpack_list(elements[left]);
            if (window_counts[left_list] <= 1) {
                break;
            }
            --window_counts[left_list];
            ++left;
        }

        const int left_value = unpack_value(elements[left], min_value);
        const int right_value = unpack_value(elements[right], min_value);
        const auto width = static_cast<std::int64_t>(right_value) - static_cast<std::int64_t>(left_value);
        if (width < best_width) {
            best = ValueRange{.left = left_value, .right = right_value};
            best_width = width;
        }
    }
    return best;
}

}  // namespace

class Solution {
public:
    auto smallestRange(std::vector<std::vector<int>>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (nums.empty()) {
            return {};
        }

        std::size_t total = 0;
        int min_value = nums.front().front();
        int max_value = nums.front().back();
        for (const auto& list : nums) {
            total += list.size();
            min_value = std::min(min_value, list.front());
            max_value = std::max(max_value, list.back());
        }

        const auto span = static_cast<std::int64_t>(max_value) - static_cast<std::int64_t>(min_value) + 1;
        const bool use_counting = span <= static_cast<std::int64_t>(total) * kCountingSpanRatio
            && total <= std::numeric_limits<std::uint32_t>::max();
        const std::vector<std::uint64_t> elements = use_counting
            ? collect_counting_sorted(nums, min_value, max_value, total)
            : collect_compare_sorted(nums, min_value, total);

        const ValueRange best = find_smallest_range(elements, nums.size(), min_value);
        return {best.left, best.right};
    }
};
