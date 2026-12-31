#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace {

constexpr std::size_t kBlockSize = 16;

struct Bounds {
    std::int64_t lower;
    std::int64_t upper;
};

struct RunPair {
    const std::int64_t* left;
    const std::int64_t* middle;
    const std::int64_t* end;
};

struct Workspace {
    std::vector<std::int64_t> prefix_sums;
    std::vector<std::int64_t> buffer;
};

auto workspace() -> Workspace& {
    thread_local Workspace instance;
    return instance;
}

auto count_within_block(const std::int64_t* data, const std::size_t size, const Bounds& bounds) -> std::int64_t {
    std::int64_t pair_count = 0;
    for (std::size_t right = 1; right < size; ++right) {
        const std::int64_t value = data[right];
        for (std::size_t left = 0; left < right; ++left) {
            const std::int64_t difference = value - data[left];
            if (difference >= bounds.lower && difference <= bounds.upper) {
                ++pair_count;
            }
        }
    }

    return pair_count;
}

auto count_cross_pairs(const RunPair& run, const Bounds& bounds) -> std::int64_t {
    std::int64_t pair_count = 0;
    const std::int64_t* low = run.middle;
    const std::int64_t* high = run.middle;

    for (const std::int64_t* it = run.left; it != run.middle; ++it) {
        const std::int64_t value = *it;
        while (low != run.end && *low - value < bounds.lower) {
            ++low;
        }
        while (high != run.end && *high - value <= bounds.upper) {
            ++high;
        }
        pair_count += static_cast<std::int64_t>(high - low);
    }

    return pair_count;
}

auto merge_and_count(const RunPair& run, std::int64_t* output, const Bounds& bounds) -> std::int64_t {
    const auto left_size = static_cast<std::size_t>(run.middle - run.left);
    const auto right_size = static_cast<std::size_t>(run.end - run.middle);
    if (left_size == 0 || right_size == 0) {
        std::memcpy(output, run.left, (left_size + right_size) * sizeof(std::int64_t));
        return 0;
    }
    if (*(run.middle - 1) <= *run.middle) {
        std::memcpy(output, run.left, (left_size + right_size) * sizeof(std::int64_t));
        return count_cross_pairs(run, bounds);
    }
    if (*(run.end - 1) <= *run.left) {
        std::memcpy(output, run.middle, right_size * sizeof(std::int64_t));
        std::memcpy(output + right_size, run.left, left_size * sizeof(std::int64_t));
        return count_cross_pairs(run, bounds);
    }

    std::int64_t pair_count = 0;
    const std::int64_t* left_it = run.left;
    const std::int64_t* low = run.left;
    const std::int64_t* high = run.left;
    const std::int64_t* right_it = run.middle;

    while (right_it != run.end) {
        if (left_it != run.middle && *left_it <= *right_it) {
            *output++ = *left_it++;
            continue;
        }

        const std::int64_t value = *right_it;
        while (low != run.middle && *low < value - bounds.upper) {
            ++low;
        }
        while (high != run.middle && *high <= value - bounds.lower) {
            ++high;
        }
        pair_count += static_cast<std::int64_t>(high - low);
        *output++ = *right_it++;
    }

    if (left_it != run.middle) {
        std::memcpy(output, left_it, static_cast<std::size_t>(run.middle - left_it) * sizeof(std::int64_t));
    }

    return pair_count;
}

auto merge_level(const std::int64_t* current, std::int64_t* next, const std::size_t total,
                 const std::size_t width, const Bounds& bounds) -> std::int64_t {
    std::int64_t pair_count = 0;
    const std::size_t step = width * 2;
    for (std::size_t start = 0; start < total; start += step) {
        const std::size_t middle = std::min(start + width, total);
        const std::size_t end = std::min(start + step, total);
        const RunPair run{.left = current + start, .middle = current + middle, .end = current + end};
        pair_count += merge_and_count(run, next + start, bounds);
    }

    return pair_count;
}

}  // namespace

class Solution {
public:
    auto countRangeSum(std::vector<int>& nums, int lower, int upper) -> int {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        const std::size_t size = nums.size();
        const std::size_t total = size + 1;

        Workspace& space = workspace();
        std::vector<std::int64_t>& prefix_sums = space.prefix_sums;
        std::vector<std::int64_t>& buffer = space.buffer;
        prefix_sums.resize(total);
        buffer.resize(total);

        std::uint32_t nonzero_bits = 0;
        prefix_sums[0] = 0;
        for (std::size_t i = 0; i < size; ++i) {
            nonzero_bits |= static_cast<std::uint32_t>(nums[i]);
            prefix_sums[i + 1] = prefix_sums[i] + static_cast<std::int64_t>(nums[i]);
        }

        if (nonzero_bits == 0) {
            const auto zero_pairs = static_cast<std::int64_t>(size) * static_cast<std::int64_t>(total) / 2;
            const bool zero_in_range = lower <= 0 && upper >= 0;
            return static_cast<int>(zero_in_range ? zero_pairs : 0);
        }

        const Bounds bounds{.lower = lower, .upper = upper};
        std::int64_t answer = 0;

        for (std::size_t start = 0; start < total; start += kBlockSize) {
            const std::size_t stop = std::min(start + kBlockSize, total);
            answer += count_within_block(prefix_sums.data() + start, stop - start, bounds);
            std::sort(prefix_sums.begin() + static_cast<std::ptrdiff_t>(start),
                      prefix_sums.begin() + static_cast<std::ptrdiff_t>(stop));
        }

        std::int64_t* current = prefix_sums.data();
        std::int64_t* next = buffer.data();
        for (std::size_t width = kBlockSize; width < total; width *= 2) {
            answer += merge_level(current, next, total, width, bounds);
            std::swap(current, next);
        }

        return static_cast<int>(answer);
    }
};
