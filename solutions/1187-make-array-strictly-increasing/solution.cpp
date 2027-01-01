#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr int kBufferSize = 2048;
constexpr unsigned kSortBucketBits = 10U;
constexpr int kSortBucketCount = static_cast<int>(1U << kSortBucketBits);
constexpr unsigned kRankBucketBits = 11U;
constexpr int kRankBucketCount = static_cast<int>(1U << kRankBucketBits);
constexpr int kFenwickCapacity = 4096;
constexpr int kLinearBucketLimit = 16;
constexpr std::uint32_t kSentinelValue = 0xFFFFFFFFU;

struct ValueRange {
    std::uint32_t min_value;
    std::uint32_t max_value;
};

auto is_strictly_increasing(const std::vector<int>& values) -> bool {
    const int count = static_cast<int>(values.size());
    const int* input = values.data();
    for (int i = 1; i < count; ++i) {
        if (input[i - 1] >= input[i]) {
            return false;
        }
    }
    return true;
}

auto copy_values(const std::vector<int>& source, std::uint32_t* destination) -> ValueRange {
    const int count = static_cast<int>(source.size());
    const int* input = source.data();
    auto min_value = static_cast<std::uint32_t>(input[0]);
    std::uint32_t max_value = min_value;
    destination[0] = min_value;
    for (int i = 1; i < count; ++i) {
        const auto value = static_cast<std::uint32_t>(input[i]);
        destination[i] = value;
        min_value = std::min(value, min_value);
        max_value = std::max(value, max_value);
    }
    return ValueRange{.min_value = min_value, .max_value = max_value};
}

struct SortContext {
    const std::uint32_t* values;
    std::uint32_t* scratch;
    int count;
    std::uint32_t min_value;
    unsigned shift;
};

auto sort_values(const SortContext& context) -> void {
    const std::uint32_t* values = context.values;
    std::uint32_t* scratch = context.scratch;
    const int count = context.count;
    const std::uint32_t min_value = context.min_value;
    const unsigned shift = context.shift;

    std::array<int, kSortBucketCount + 1> bucket_ends_storage{};
    int* const bucket_ends = bucket_ends_storage.data();
    for (int i = 0; i < count; ++i) {
        const auto bucket = static_cast<int>((values[i] - min_value) >> shift);
        ++bucket_ends[bucket + 1];
    }
    int max_bucket = 0;
    for (int bucket = 0; bucket < kSortBucketCount; ++bucket) {
        const int bucket_size = bucket_ends[bucket + 1];
        max_bucket = std::max(bucket_size, max_bucket);
        bucket_ends[bucket + 1] += bucket_ends[bucket];
    }
    for (int i = 0; i < count; ++i) {
        const std::uint32_t value = values[i];
        const auto bucket = static_cast<int>((value - min_value) >> shift);
        scratch[bucket_ends[bucket]] = value;
        ++bucket_ends[bucket];
    }

    if (max_bucket <= kLinearBucketLimit) {
        // Buckets are ordered relative to each other, so one insertion pass completes the sort.
        for (int i = 1; i < count; ++i) {
            const std::uint32_t value = scratch[i];
            int position = i - 1;
            while (position >= 0 && scratch[position] > value) {
                scratch[position + 1] = scratch[position];
                --position;
            }
            scratch[position + 1] = value;
        }
        return;
    }

    int begin = 0;
    for (int bucket = 0; bucket < kSortBucketCount; ++bucket) {
        const int end = bucket_ends[bucket];
        std::sort(scratch + begin, scratch + end);
        begin = end;
    }
}

struct RankTable {
    const std::uint32_t* sorted_values;
    const int* bucket_starts;
    int value_count;
    std::uint32_t min_value;
    std::uint32_t max_value;
    unsigned shift;
};

auto find_lower_rank(const RankTable& table, std::uint32_t value) -> int {
    if (value < table.min_value) {
        return 0;
    }
    if (value > table.max_value) {
        return table.value_count;
    }
    const auto bucket = static_cast<int>((value - table.min_value) >> table.shift);
    int lower = table.bucket_starts[bucket];
    const int upper_bound = table.bucket_starts[bucket + 1];
    if (upper_bound - lower > kLinearBucketLimit) {
        unsigned position = 0U;
        for (unsigned step = static_cast<unsigned>(kBufferSize) / 2U; step > 0U; step >>= 1U) {
            const unsigned candidate = position + step;
            const bool less = table.sorted_values[candidate - 1U] < value;
            position = less ? candidate : position;
        }
        return static_cast<int>(position);
    }
    while (table.sorted_values[lower] < value) {
        ++lower;
    }
    return lower;
}

struct DedupeContext {
    std::uint32_t* values;
    int count;
    std::uint32_t min_value;
    unsigned shift;
    int* bucket_starts;
};

auto deduplicate_values(const DedupeContext& context) -> int {
    std::uint32_t* values = context.values;
    int* bucket_starts = context.bucket_starts;
    int value_count = 0;
    std::uint32_t previous = 0U;
    for (int i = 0; i < context.count; ++i) {
        const std::uint32_t value = values[i];
        if (value_count == 0 || value != previous) {
            values[value_count] = value;
            previous = value;
            const auto bucket = static_cast<int>((value - context.min_value) >> context.shift);
            ++bucket_starts[bucket + 1];
            ++value_count;
        }
    }
    for (int i = value_count; i < kBufferSize; ++i) {
        values[i] = kSentinelValue;
    }
    for (int bucket = 0; bucket < kRankBucketCount; ++bucket) {
        bucket_starts[bucket + 1] += bucket_starts[bucket];
    }
    return value_count;
}

struct TransitionContext {
    const int* arr1;
    int length;
    const std::uint32_t* sorted_values;
    const int* bucket_starts;
    int value_count;
    std::uint32_t min_value;
    std::uint32_t max_value;
    unsigned rank_shift;
    int* update_positions;
    int* thresholds;
    bool* adjacent_ok;
    bool* suffix_ok;
};

auto prepare_transitions(const TransitionContext& context) -> int {
    const RankTable table{
        .sorted_values = context.sorted_values,
        .bucket_starts = context.bucket_starts,
        .value_count = context.value_count,
        .min_value = context.min_value,
        .max_value = context.max_value,
        .shift = context.rank_shift,
    };
    int max_update_position = 0;
    context.adjacent_ok[0] = false;
    for (int i = 0; i < context.length; ++i) {
        const auto value = static_cast<std::uint32_t>(context.arr1[i]);
        const int lower = find_lower_rank(table, value);
        const bool present = table.sorted_values[lower] == value;
        const int update_position = lower + (present ? 1 : 0) - i + context.length;
        const int threshold = lower - i + 1 + context.length;
        context.update_positions[i] = update_position;
        context.thresholds[i] = threshold;
        max_update_position = std::max(update_position, max_update_position);
        context.suffix_ok[i] = update_position <= context.value_count + 1;
        if (i >= 1) {
            context.adjacent_ok[i] = context.arr1[i - 1] < context.arr1[i] &&
                                     context.update_positions[i - 1] <= threshold;
        }
    }
    return max_update_position;
}

struct FenwickState {
    int* tree_;
    int min_inserted_;
    int max_inserted_;
    int max_inserted_level_;

    [[nodiscard]] auto query(int threshold) const -> int {
        if (threshold >= max_inserted_) {
            return max_inserted_level_;
        }
        if (threshold < min_inserted_) {
            return 0;
        }
        int best = 0;
        auto index = static_cast<unsigned>(threshold);
        while (index > 0U) {
            best = std::max(best, tree_[index]);
            index &= index - 1U;
        }
        return best;
    }
};

struct DpContext {
    int length;
    int value_count;
    int tree_size;
    const int* update_positions;
    const int* thresholds;
    const bool* adjacent_ok;
    const bool* suffix_ok;
    int* kept;
    int* tree;
};

auto solve_dp(const DpContext& context) -> int {
    FenwickState state{
        .tree_ = context.tree,
        .min_inserted_ = context.tree_size + 1,
        .max_inserted_ = 0,
        .max_inserted_level_ = 0,
    };
    int best_kept = context.value_count >= context.length ? 0 : -1;
    const auto limit = static_cast<unsigned>(context.tree_size);
    for (int i = 0; i < context.length; ++i) {
        if (i >= 2) {
            const int level = context.kept[i - 2];
            if (level > 0) {
                const int position = context.update_positions[i - 2];
                state.min_inserted_ = std::min(position, state.min_inserted_);
                state.max_inserted_ = std::max(position, state.max_inserted_);
                state.max_inserted_level_ = std::max(level, state.max_inserted_level_);
                auto node = static_cast<unsigned>(position);
                while (node <= limit) {
                    state.tree_[node] = std::max(state.tree_[node], level);
                    node += node & (~node + 1U);
                }
            }
        }

        const int threshold = context.thresholds[i];
        int best_previous = state.query(threshold);
        if (context.adjacent_ok[i]) {
            best_previous = std::max(best_previous, context.kept[i - 1]);
        }

        int current = 0;
        if (best_previous > 0) {
            current = best_previous + 1;
        } else if (threshold >= context.length + 1) {
            current = 1;
        }
        context.kept[i] = current;
        if (current > 0 && current > best_kept && context.suffix_ok[i]) {
            best_kept = current;
        }
    }
    return best_kept < 0 ? -1 : context.length - best_kept;
}

}  // namespace

class Solution {
public:
    auto makeArrayIncreasing(std::vector<int>& arr1, std::vector<int>& arr2) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        if (is_strictly_increasing(arr1)) {
            return 0;
        }
        const int value_input_count = static_cast<int>(arr2.size());
        if (value_input_count == 0) {
            return -1;
        }

        std::array<std::uint32_t, kBufferSize> raw_values;
        std::array<std::uint32_t, kBufferSize> sorted_values;
        std::array<int, kRankBucketCount + 1> rank_starts_storage{};
        std::array<int, kBufferSize> update_positions;
        std::array<int, kBufferSize> thresholds;
        std::array<bool, kBufferSize> adjacent_ok;
        std::array<bool, kBufferSize> suffix_ok;
        std::array<int, kBufferSize> kept;
        std::array<int, kFenwickCapacity> fenwick{};

        const ValueRange range = copy_values(arr2, raw_values.data());
        const auto range_bits = static_cast<unsigned>(std::bit_width(range.max_value - range.min_value));
        const unsigned sort_shift = range_bits > kSortBucketBits ? range_bits - kSortBucketBits : 0U;
        const unsigned rank_shift = range_bits > kRankBucketBits ? range_bits - kRankBucketBits : 0U;

        sort_values(SortContext{
            .values = raw_values.data(),
            .scratch = sorted_values.data(),
            .count = value_input_count,
            .min_value = range.min_value,
            .shift = sort_shift,
        });
        const int value_count = deduplicate_values(DedupeContext{
            .values = sorted_values.data(),
            .count = value_input_count,
            .min_value = range.min_value,
            .shift = rank_shift,
            .bucket_starts = rank_starts_storage.data(),
        });

        const int length = static_cast<int>(arr1.size());
        const int max_update_position = prepare_transitions(TransitionContext{
            .arr1 = arr1.data(),
            .length = length,
            .sorted_values = sorted_values.data(),
            .bucket_starts = rank_starts_storage.data(),
            .value_count = value_count,
            .min_value = range.min_value,
            .max_value = range.max_value,
            .rank_shift = rank_shift,
            .update_positions = update_positions.data(),
            .thresholds = thresholds.data(),
            .adjacent_ok = adjacent_ok.data(),
            .suffix_ok = suffix_ok.data(),
        });

        return solve_dp(DpContext{
            .length = length,
            .value_count = value_count,
            .tree_size = max_update_position,
            .update_positions = update_positions.data(),
            .thresholds = thresholds.data(),
            .adjacent_ok = adjacent_ok.data(),
            .suffix_ok = suffix_ok.data(),
            .kept = kept.data(),
            .tree = fenwick.data(),
        });
    }
};
