#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>
#include <vector>

namespace {

constexpr std::size_t kBlockSize = 16;
constexpr std::size_t kChunkSize = 4;
constexpr std::size_t kRadixBuckets = 2048;
constexpr unsigned kRadixBits = 11;
constexpr std::uint32_t kRadixMask = 2047U;
constexpr std::uint32_t kSignBit = 0x80000000U;
constexpr std::int64_t kSmallSpanLimit = 32768;
constexpr std::size_t kRadixMinTotal = 64;
constexpr std::int64_t kSparsePairLimit = 2000000;
constexpr std::int64_t kSparseEstimateCap = 8000000;
constexpr std::int64_t kDenseWindowThreshold = 128;
constexpr std::int64_t kInt32Min = -2147483647LL - 1;
constexpr std::int64_t kInt32Max = 2147483647LL;

struct Bounds {
    std::int64_t lower;
    std::int64_t upper;
};

struct SeriesShape {
    std::int64_t min_value;
    std::int64_t span;
};

struct Entry {
    std::int32_t value;
    std::uint32_t index;
};

struct ValueRange {
    const std::int32_t* values;
    std::size_t total;
    std::int64_t min_value;
    std::int64_t span;
};

struct SparseWindow {
    std::int64_t low_diff;
    std::int64_t high_diff;
    bool pos_active;
    bool neg_active;
};

struct PairCursor {
    std::size_t low;
    std::size_t high;
};

struct RunPair {
    const std::int64_t* left;
    const std::int64_t* middle;
    const std::int64_t* end;
};

struct Workspace {
    std::vector<std::int64_t> prefix_sums;
    std::vector<std::int64_t> buffer;
    std::vector<std::int32_t> sorted_values;
    std::vector<std::int32_t> key_buffer;
    std::vector<std::int32_t> counts;
    std::vector<Entry> entries;
    std::vector<Entry> entry_buffer;
    std::vector<std::int32_t> fenwick;
};

auto workspace() -> Workspace& {
    thread_local Workspace instance;
    return instance;
}

auto total_pairs(const std::size_t total) -> std::int64_t {
    return static_cast<std::int64_t>(total) * static_cast<std::int64_t>(total - 1) / 2;
}

constexpr std::array<std::pair<int, int>, 63> kBlockNetwork = {
    {
        {0, 1}, {2, 3}, {0, 2}, {1, 3}, {1, 2}, {4, 5}, {6, 7}, {4, 6},
        {5, 7}, {5, 6}, {0, 4}, {2, 6}, {2, 4}, {1, 5}, {3, 7}, {3, 5},
        {1, 2}, {3, 4}, {5, 6}, {8, 9}, {10, 11}, {8, 10}, {9, 11}, {9, 10},
        {12, 13}, {14, 15}, {12, 14}, {13, 15}, {13, 14}, {8, 12}, {10, 14}, {10, 12},
        {9, 13}, {11, 15}, {11, 13}, {9, 10}, {11, 12}, {13, 14}, {0, 8}, {4, 12},
        {4, 8}, {2, 10}, {6, 14}, {6, 10}, {2, 4}, {6, 8}, {10, 12}, {1, 9},
        {5, 13}, {5, 9}, {3, 11}, {7, 15}, {7, 11}, {3, 5}, {7, 9}, {11, 13},
        {1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10}, {11, 12}, {13, 14},
    },
};

auto sort_block_network(std::int64_t* data) -> void {
    for (const auto& [first_index, second_index] : kBlockNetwork) {
        const std::int64_t first = data[first_index];
        const std::int64_t second = data[second_index];
        data[first_index] = std::min(first, second);
        data[second_index] = std::max(first, second);
    }
}

auto count_within_block(const std::int64_t* data, const std::size_t size, const Bounds& bounds) -> std::int64_t {
    const auto low = static_cast<std::uint64_t>(bounds.lower);
    const auto width = static_cast<std::uint64_t>(bounds.upper - bounds.lower);
    std::int64_t pair_count = 0;
    for (std::size_t right = 1; right < size; ++right) {
        const std::int64_t value = data[right];
        std::int64_t inner = 0;
        for (std::size_t left = 0; left < right; ++left) {
            const auto difference = static_cast<std::uint64_t>(value - data[left]);
            inner += static_cast<std::int64_t>(difference - low <= width ? 1 : 0);
        }
        pair_count += inner;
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

auto count_by_merge(const std::size_t total, const Bounds& bounds) -> std::int64_t {
    Workspace& space = workspace();
    std::int64_t* prefix_sums = space.prefix_sums.data();
    std::int64_t* buffer = space.buffer.data();

    std::int64_t answer = 0;
    for (std::size_t start = 0; start < total; start += kBlockSize) {
        const std::size_t stop = std::min(start + kBlockSize, total);
        const std::size_t count = stop - start;
        std::int64_t* data = prefix_sums + start;
        answer += count_within_block(data, count, bounds);
        if (count == kBlockSize) {
            sort_block_network(data);
        } else {
            std::sort(data, data + count);
        }
    }

    std::int64_t* current = prefix_sums;
    std::int64_t* next = buffer;
    for (std::size_t width = kBlockSize; width < total; width *= 2) {
        const std::size_t step = width * 2;
        if (step >= total) {
            const RunPair last{.left = current, .middle = current + width, .end = current + total};
            answer += count_cross_pairs(last, bounds);
            break;
        }
        for (std::size_t start = 0; start < total; start += step) {
            const std::size_t middle = std::min(start + width, total);
            const std::size_t end = std::min(start + step, total);
            const RunPair run{.left = current + start, .middle = current + middle, .end = current + end};
            answer += merge_and_count(run, next + start, bounds);
        }
        std::swap(current, next);
    }

    return answer;
}

auto count_monotone(const std::int64_t* data, const std::size_t total, const Bounds& bounds) -> std::int64_t {
    std::int64_t answer = 0;
    std::size_t low = 0;
    std::size_t high = 0;
    for (std::size_t j = 1; j < total; ++j) {
        const std::int64_t value = data[j];
        while (low < j && data[low] < value - bounds.upper) {
            ++low;
        }
        while (high < j && data[high] <= value - bounds.lower) {
            ++high;
        }
        answer += static_cast<std::int64_t>(high - low);
    }
    return answer;
}

auto count_by_fenwick(const std::size_t total, const SeriesShape& shape, const Bounds& bounds) -> std::int64_t {
    Workspace& space = workspace();
    const std::int64_t* prefix_sums = space.prefix_sums.data();
    std::vector<std::int32_t>& tree = space.fenwick;
    const std::size_t size = static_cast<std::size_t>(shape.span) + 1;
    tree.assign(size + 1, 0);
    std::int32_t* const data = tree.data();
    const auto clamp_index = [size](const std::int64_t index) -> std::size_t {
        if (index <= 0) {
            return 0;
        }
        return std::min(static_cast<std::size_t>(index), size);
    };
    const auto prefix_count = [data](std::size_t index) -> std::int64_t {
        std::int64_t sum = 0;
        for (; index > 0; index &= index - 1) {
            sum += data[index];
        }
        return sum;
    };

    std::int64_t answer = 0;
    for (std::size_t i = 0; i < total; ++i) {
        const std::int64_t value = prefix_sums[i];
        const std::size_t high_index = clamp_index(value - bounds.lower - shape.min_value + 1);
        const std::size_t low_index = clamp_index(value - bounds.upper - shape.min_value);
        answer += prefix_count(high_index) - prefix_count(low_index);
        const auto start_index = static_cast<std::size_t>(value - shape.min_value) + 1;
        for (std::size_t index = start_index; index <= size; index += index & (~index + 1)) {
            ++data[index];
        }
    }
    return answer;
}

auto radix_key(const std::int32_t value, const std::int64_t base) -> std::uint32_t {
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(value) - base);
}

auto radix_key(const Entry& entry, const std::int64_t base) -> std::uint32_t {
    return radix_key(entry.value, base);
}

auto radix_passes(const std::int64_t span) -> unsigned {
    const auto key_span = static_cast<std::uint32_t>(span);
    const auto bits = static_cast<unsigned>(std::bit_width(key_span));
    return (bits + kRadixBits - 1) / kRadixBits;
}

template <typename Element>
auto radix_sort(Element* values, const std::size_t total, Element* scratch, const SeriesShape& shape) -> Element* {
    Workspace& space = workspace();
    space.counts.resize(kRadixBuckets);
    std::int32_t* const counts = space.counts.data();
    Element* source = values;
    Element* target = scratch;
    const unsigned passes = radix_passes(shape.span);
    for (unsigned pass = 0; pass < passes; ++pass) {
        const unsigned shift = pass * kRadixBits;
        std::memset(counts, 0, kRadixBuckets * sizeof(std::int32_t));
        for (std::size_t i = 0; i < total; ++i) {
            const std::uint32_t digit = (radix_key(source[i], shape.min_value) >> shift) & kRadixMask;
            ++counts[digit];
        }
        std::int32_t offset = 0;
        for (std::size_t bucket = 0; bucket < kRadixBuckets; ++bucket) {
            const std::int32_t bucket_count = counts[bucket];
            counts[bucket] = offset;
            offset += bucket_count;
        }
        for (std::size_t i = 0; i < total; ++i) {
            const std::uint32_t digit = (radix_key(source[i], shape.min_value) >> shift) & kRadixMask;
            target[counts[digit]++] = source[i];
        }
        std::swap(source, target);
    }
    return source;
}

auto count_within_bound_branchy(const ValueRange& range, const std::int64_t bound) -> std::int64_t {
    const std::int32_t* const values = range.values;
    std::int64_t answer = 0;
    std::size_t high = 0;
    for (std::size_t anchor = 0; anchor < range.total; ++anchor) {
        high = std::max(high, anchor + 1);
        const std::int64_t limit = static_cast<std::int64_t>(values[anchor]) + bound;
        while (high < range.total && static_cast<std::int64_t>(values[high]) <= limit) {
            ++high;
        }
        answer += static_cast<std::int64_t>(high - anchor - 1);
    }
    return answer;
}

auto compare_exchange(std::uint64_t& first, std::uint64_t& second) -> void {
    const std::uint64_t low = std::min(first, second);
    const std::uint64_t high = std::max(first, second);
    first = low;
    second = high;
}

auto count_within_bound_chunks(const ValueRange& range, const std::int64_t bound) -> std::int64_t {
    const std::int32_t* const values = range.values;
    const auto plain_key = [&range, &values](const std::size_t index) -> std::uint64_t {
        return static_cast<std::uint64_t>(static_cast<std::int64_t>(values[index]) - range.min_value) * 2U;
    };
    const auto shifted_key = [&range, &values, bound](const std::size_t index) -> std::uint64_t {
        return (static_cast<std::uint64_t>(static_cast<std::int64_t>(values[index]) - range.min_value + bound) * 2U)
            + 1U;
    };

    // Bitonic 4+4 merge of plain values against values shifted by bound counts pairs beyond bound
    // branchlessly; keys carry a side bit so ties order the plain value first.
    std::int64_t exceed = 0;
    std::int64_t below_shifted = 0;
    std::size_t shifted_pos = 0;
    std::size_t plain_pos = 0;
    while (shifted_pos + kChunkSize <= range.total && plain_pos + kChunkSize <= range.total) {
        std::uint64_t merged0 = std::min(plain_key(plain_pos), shifted_key(shifted_pos + 3));
        std::uint64_t merged1 = std::min(plain_key(plain_pos + 1), shifted_key(shifted_pos + 2));
        std::uint64_t merged2 = std::min(plain_key(plain_pos + 2), shifted_key(shifted_pos + 1));
        std::uint64_t merged3 = std::min(plain_key(plain_pos + 3), shifted_key(shifted_pos));
        compare_exchange(merged0, merged2);
        compare_exchange(merged1, merged3);
        compare_exchange(merged0, merged1);
        compare_exchange(merged2, merged3);

        const int side0 = static_cast<int>(merged0 & 1U);
        const int side1 = static_cast<int>(merged1 & 1U);
        const int side2 = static_cast<int>(merged2 & 1U);
        const int side3 = static_cast<int>(merged3 & 1U);
        const int shifted_count = side0 + side1 + side2 + side3;
        const std::int64_t inside = (static_cast<std::int64_t>(side0) * (3 - side1 - side2 - side3))
            + (static_cast<std::int64_t>(side1) * (2 - side2 - side3))
            + (static_cast<std::int64_t>(side2) * (1 - side3));
        exceed += (static_cast<std::int64_t>(kChunkSize - static_cast<std::size_t>(shifted_count)) * below_shifted)
            + inside;
        below_shifted += static_cast<std::int64_t>(shifted_count);
        shifted_pos += static_cast<std::size_t>(shifted_count);
        plain_pos += kChunkSize - static_cast<std::size_t>(shifted_count);
    }
    while (shifted_pos < range.total && plain_pos < range.total) {
        if (static_cast<std::int64_t>(values[shifted_pos]) + bound < static_cast<std::int64_t>(values[plain_pos])) {
            ++shifted_pos;
        } else {
            exceed += static_cast<std::int64_t>(shifted_pos);
            ++plain_pos;
        }
    }
    if (plain_pos < range.total) {
        exceed += static_cast<std::int64_t>(range.total - plain_pos) * static_cast<std::int64_t>(range.total);
    }
    return total_pairs(range.total) - exceed;
}

// For symmetric bounds [-bound, bound] the pair order is irrelevant: the answer counts unordered pairs
// whose absolute difference is at most bound.
auto count_sorted_within_bound(const ValueRange& range, const std::int64_t bound) -> std::int64_t {
    const std::int64_t window_estimate =
        static_cast<std::int64_t>(range.total) * (bound + 1) / (range.span + 1);
    if (window_estimate >= kDenseWindowThreshold) {
        return count_within_bound_branchy(range, bound);
    }
    return count_within_bound_chunks(range, bound);
}

auto count_symmetric(const std::size_t total, const SeriesShape& shape, const std::int64_t bound) -> std::int64_t {
    if (shape.span <= bound) {
        return total_pairs(total);
    }
    Workspace& space = workspace();
    const std::int64_t* prefix_sums = space.prefix_sums.data();
    std::vector<std::int32_t>& values = space.sorted_values;
    std::vector<std::int32_t>& scratch = space.key_buffer;
    values.resize(total);
    scratch.resize(total);
    for (std::size_t i = 0; i < total; ++i) {
        values[i] = static_cast<std::int32_t>(prefix_sums[i]);
    }
    const std::int32_t* sorted = radix_sort(values.data(), total, scratch.data(), shape);
    const ValueRange range{
        .values = sorted,
        .total = total,
        .min_value = shape.min_value,
        .span = shape.span,
    };
    return count_sorted_within_bound(range, bound);
}

auto advance_cursor(const Entry* sorted, const std::size_t anchor, const SparseWindow& window, PairCursor& cursor,
                    const std::size_t total) -> void {
    const std::int64_t value = sorted[anchor].value;
    cursor.low = std::max(cursor.low, anchor + 1);
    while (cursor.low < total && static_cast<std::int64_t>(sorted[cursor.low].value) < value + window.low_diff) {
        ++cursor.low;
    }
    cursor.high = std::max(cursor.high, cursor.low);
    while (cursor.high < total
           && static_cast<std::int64_t>(sorted[cursor.high].value) <= value + window.high_diff) {
        ++cursor.high;
    }
}

auto count_sparse_pairs(const Entry* sorted, const std::size_t total, const Bounds& bounds,
                        const SparseWindow& window) -> std::int64_t {
    std::int64_t candidates = 0;
    PairCursor cursor{.low = 1, .high = 1};
    for (std::size_t anchor = 0; anchor < total; ++anchor) {
        advance_cursor(sorted, anchor, window, cursor, total);
        candidates += static_cast<std::int64_t>(cursor.high - cursor.low);
        if (candidates > kSparsePairLimit) {
            return -1;
        }
    }

    std::int64_t answer = 0;
    cursor = PairCursor{.low = 1, .high = 1};
    for (std::size_t anchor = 0; anchor < total; ++anchor) {
        advance_cursor(sorted, anchor, window, cursor, total);
        const std::int64_t value = sorted[anchor].value;
        const std::uint32_t index = sorted[anchor].index;
        for (std::size_t probe = cursor.low; probe < cursor.high; ++probe) {
            const std::int64_t difference = static_cast<std::int64_t>(sorted[probe].value) - value;
            const bool forward =
                window.pos_active && difference >= bounds.lower && difference <= bounds.upper;
            const bool backward =
                window.neg_active && difference >= -bounds.upper && difference <= -bounds.lower;
            const bool ordered = index < sorted[probe].index;
            answer += static_cast<std::int64_t>((forward && ordered) || (backward && !ordered) ? 1 : 0);
        }
    }
    return answer;
}

auto count_asymmetric_sparse(const std::size_t total, const SeriesShape& shape, const Bounds& bounds)
    -> std::int64_t {
    SparseWindow window{};
    window.pos_active = bounds.upper >= std::max<std::int64_t>(bounds.lower, 0);
    window.neg_active = -bounds.lower >= std::max<std::int64_t>(-bounds.upper, 0);
    if (!window.pos_active && !window.neg_active) {
        return 0;
    }
    const std::int64_t pos_low = std::max<std::int64_t>(bounds.lower, 0);
    const std::int64_t neg_low = std::max<std::int64_t>(-bounds.upper, 0);
    window.low_diff = window.pos_active ? pos_low : neg_low;
    window.high_diff = window.pos_active ? bounds.upper : -bounds.lower;
    if (window.neg_active) {
        window.low_diff = std::min(window.low_diff, neg_low);
        window.high_diff = std::max(window.high_diff, -bounds.lower);
    }
    const std::int64_t estimate =
        static_cast<std::int64_t>(total) * (window.high_diff - window.low_diff + 1) / (shape.span + 1);
    if (estimate > kSparseEstimateCap) {
        return -1;
    }

    Workspace& space = workspace();
    const std::int64_t* prefix_sums = space.prefix_sums.data();
    std::vector<Entry>& entries = space.entries;
    std::vector<Entry>& scratch = space.entry_buffer;
    entries.resize(total);
    scratch.resize(total);
    for (std::size_t i = 0; i < total; ++i) {
        entries[i] = Entry{.value = static_cast<std::int32_t>(prefix_sums[i]),
                           .index = static_cast<std::uint32_t>(i),};
    }
    const Entry* sorted = radix_sort(entries.data(), total, scratch.data(), shape);
    return count_sparse_pairs(sorted, total, bounds, window);
}

auto count_general(const std::size_t total, const SeriesShape& shape, const bool fits_int32, const Bounds& bounds)
    -> std::int64_t {
    if (fits_int32 && total >= kRadixMinTotal) {
        if (bounds.lower == -bounds.upper) {
            return count_symmetric(total, shape, bounds.upper);
        }
        if (shape.span > kSmallSpanLimit) {
            const std::int64_t sparse = count_asymmetric_sparse(total, shape, bounds);
            if (sparse >= 0) {
                return sparse;
            }
        }
    }
    if (shape.span <= kSmallSpanLimit) {
        return count_by_fenwick(total, shape, bounds);
    }
    return count_by_merge(total, bounds);
}

}  // namespace

class Solution {
public:
    auto countRangeSum(std::vector<int>& nums, int lower, int upper) -> int {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        const std::size_t size = nums.size();
        const std::size_t total = size + 1;

        Workspace& space = workspace();
        std::vector<std::int64_t>& prefix_sums = space.prefix_sums;
        prefix_sums.resize(total);

        std::uint32_t nonzero_bits = 0;
        std::uint32_t negative_bits = 0;
        std::uint32_t positive_bits = 0;
        std::int64_t running = 0;
        std::int64_t min_value = 0;
        std::int64_t max_value = 0;
        prefix_sums[0] = 0;
        for (std::size_t i = 0; i < size; ++i) {
            const int raw = nums[i];
            nonzero_bits |= static_cast<std::uint32_t>(raw);
            negative_bits |= static_cast<std::uint32_t>(raw) & kSignBit;
            positive_bits |= static_cast<std::uint32_t>(raw > 0);
            running += static_cast<std::int64_t>(raw);
            min_value = std::min(min_value, running);
            max_value = std::max(max_value, running);
            prefix_sums[i + 1] = running;
        }
        if (nonzero_bits == 0) {
            const std::int64_t zero_pairs = static_cast<std::int64_t>(size) * static_cast<std::int64_t>(total) / 2;
            const bool zero_in_range = lower <= 0 && upper >= 0;
            return static_cast<int>(zero_in_range ? zero_pairs : 0);
        }

        const Bounds bounds{.lower = lower, .upper = upper};
        if (negative_bits == 0) {
            const std::int64_t answer = count_monotone(prefix_sums.data(), total, bounds);
            return static_cast<int>(answer);
        }
        if (positive_bits == 0) {
            std::vector<std::int64_t>& buffer = space.buffer;
            buffer.resize(total);
            for (std::size_t i = 0; i < total; ++i) {
                buffer[i] = -prefix_sums[i];
            }
            const Bounds mirrored{.lower = -bounds.upper, .upper = -bounds.lower};
            const std::int64_t answer = count_monotone(buffer.data(), total, mirrored);
            return static_cast<int>(answer);
        }

        space.buffer.resize(total);
        const SeriesShape shape{.min_value = min_value, .span = max_value - min_value};
        const bool fits_int32 = min_value >= kInt32Min && max_value <= kInt32Max;
        const std::int64_t answer = count_general(total, shape, fits_int32, bounds);
        return static_cast<int>(answer);
    }
};
