#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr std::size_t kTableSize = 1024;
constexpr std::uint32_t kTableMask = static_cast<std::uint32_t>(kTableSize - 1);
constexpr unsigned kHashShift = 32U - static_cast<unsigned>(std::countr_zero(static_cast<std::uint32_t>(kTableSize)));
constexpr std::uint32_t kHashMultiplier = 2654435761U;

// Each slot packs [generation:24 | key:32 | count:8]; a stale generation marks an empty slot.
constexpr unsigned kCountBits = 8;
constexpr unsigned kKeyShift = kCountBits;
constexpr unsigned kKeyBits = 32;
constexpr unsigned kGenerationShift = kKeyShift + kKeyBits;
constexpr std::uint64_t kCountMask = (static_cast<std::uint64_t>(1) << kCountBits) - 1U;
constexpr std::uint32_t kMaxGeneration = (std::uint32_t{1} << 24U) - 1U;

using HashTable = std::array<std::uint64_t, kTableSize>;

struct ProbeRequest {
    std::uint32_t slot;
    std::uint32_t key;
};

struct TargetSum {
    int value;
};

auto hash_slot(const std::uint32_t key) -> std::uint32_t {
    return (key * kHashMultiplier) >> kHashShift;
}

auto generation_tag_of(const std::uint32_t generation) -> std::uint64_t {
    return static_cast<std::uint64_t>(generation) << kGenerationShift;
}

auto generation_key_tag_of(const std::uint32_t generation) -> std::uint64_t {
    return static_cast<std::uint64_t>(generation) << kKeyBits;
}

auto make_entry(const std::uint64_t generation_tag, const std::uint32_t key) -> std::uint64_t {
    return generation_tag | (static_cast<std::uint64_t>(key) << kKeyShift) | 1U;
}

auto target_in_range(const std::vector<std::vector<int>>& matrix, const int target) -> bool {
    int positive_sum = 0;
    int negative_sum = 0;
    for (const std::vector<int>& row : matrix) {
        for (const int value : row) {
            if (value > 0) {
                positive_sum += value;
            } else {
                negative_sum += value;
            }
        }
    }
    return target >= negative_sum && target <= positive_sum;
}

auto build_column_prefix(const std::vector<std::vector<int>>& matrix, const int rows, const int cols, const bool transpose) -> std::vector<int> {
    std::vector<int> column_prefix(static_cast<std::size_t>(rows + 1) * static_cast<std::size_t>(cols), 0);
    int* prefix_data = column_prefix.data();
    const auto stride = static_cast<std::size_t>(cols);
    for (int row = 0; row < rows; ++row) {
        const int* previous = prefix_data + (static_cast<std::size_t>(row) * stride);
        int* current = prefix_data + (static_cast<std::size_t>(row + 1) * stride);
        if (transpose) {
            for (int col = 0; col < cols; ++col) {
                current[col] = previous[col] + matrix[static_cast<std::size_t>(col)][static_cast<std::size_t>(row)];
            }
        } else {
            const std::vector<int>& source = matrix[static_cast<std::size_t>(row)];
            for (int col = 0; col < cols; ++col) {
                current[col] = previous[col] + source[static_cast<std::size_t>(col)];
            }
        }
    }
    return column_prefix;
}

auto is_live_entry(const std::uint64_t entry, const std::uint32_t generation) -> bool {
    return (entry >> kGenerationShift) == generation;
}

auto entry_key(const std::uint64_t entry) -> std::uint32_t {
    return static_cast<std::uint32_t>(entry >> kKeyShift);
}

// Follows the linear probe chain after request.slot: increments the existing count of the key
// (returning the count seen before the increment) or inserts it fresh at the first stale slot (returning 0).
auto merge_probe_chain(std::uint64_t* slots, const std::uint32_t generation, const ProbeRequest request) -> int {
    const std::uint64_t generation_tag = generation_tag_of(generation);
    std::uint32_t slot = request.slot;
    for (;;) {
        slot = (slot + 1) & kTableMask;
        const std::uint64_t entry = slots[slot];
        if (!is_live_entry(entry, generation)) {
            slots[slot] = make_entry(generation_tag, request.key);
            return 0;
        }
        if (entry_key(entry) == request.key) {
            slots[slot] = entry + 1U;
            return static_cast<int>(entry & kCountMask);
        }
    }
}

auto find_probe_chain(const std::uint64_t* slots, const std::uint32_t generation, const ProbeRequest request) -> int {
    std::uint32_t slot = request.slot;
    for (;;) {
        slot = (slot + 1) & kTableMask;
        const std::uint64_t entry = slots[slot];
        if (!is_live_entry(entry, generation)) {
            return 0;
        }
        if (entry_key(entry) == request.key) {
            return static_cast<int>(entry & kCountMask);
        }
    }
}

auto tag_matches(const std::uint64_t entry, const std::uint64_t generation_key_tag, const std::uint32_t key) -> bool {
    return ((entry >> kCountBits) ^ generation_key_tag) == key;
}

auto count_zero_target(const int* top_row, const int* bottom_row, const int cols, std::uint64_t* slots, const std::uint32_t generation) -> int {
    const std::uint64_t generation_key_tag = generation_key_tag_of(generation);
    const std::uint64_t generation_seed = generation_tag_of(generation) | 1U;
    slots[0] = generation_seed;
    int matches = 0;
    int prefix = 0;
    for (int col = 0; col < cols; ++col) {
        prefix += bottom_row[col] - top_row[col];
        const auto key = static_cast<std::uint32_t>(prefix);
        const std::uint32_t slot = hash_slot(key);
        const std::uint64_t entry = slots[slot];
        const bool matched = tag_matches(entry, generation_key_tag, key);
        const bool live = is_live_entry(entry, generation);
        const bool conflict = live != matched;
        const std::uint64_t match_mask = 0U - static_cast<std::uint64_t>(matched);
        const std::uint64_t fresh = generation_seed | (static_cast<std::uint64_t>(key) << kKeyShift);
        slots[slot] = ((entry + 1U) & match_mask) | (fresh & ~match_mask);
        matches += static_cast<int>((entry & kCountMask) & match_mask);
        if (conflict) [[unlikely]] {
            slots[slot] = entry;
            matches += merge_probe_chain(slots, generation, ProbeRequest{.slot = slot, .key = key});
        }
    }
    return matches;
}

auto count_general_target(const int* top_row, const int* bottom_row, const int cols, std::uint64_t* slots, const std::uint32_t generation, const TargetSum target) -> int {
    const std::uint64_t generation_key_tag = generation_key_tag_of(generation);
    const std::uint64_t generation_seed = generation_tag_of(generation) | 1U;
    slots[0] = generation_seed;
    int matches = 0;
    int prefix = 0;
    for (int col = 0; col < cols; ++col) {
        prefix += bottom_row[col] - top_row[col];

        const auto wanted = static_cast<std::uint32_t>(prefix - target.value);
        const std::uint32_t wanted_slot = hash_slot(wanted);
        const std::uint64_t lookup = slots[wanted_slot];
        const bool lookup_matched = tag_matches(lookup, generation_key_tag, wanted);
        const bool lookup_live = is_live_entry(lookup, generation);
        const bool lookup_conflict = lookup_live != lookup_matched;
        matches += static_cast<int>((lookup & kCountMask) & (0U - static_cast<std::uint64_t>(lookup_matched)));
        if (lookup_conflict) [[unlikely]] {
            matches += find_probe_chain(slots, generation, ProbeRequest{.slot = wanted_slot, .key = wanted});
        }

        const auto key = static_cast<std::uint32_t>(prefix);
        const std::uint32_t slot = hash_slot(key);
        const std::uint64_t entry = slots[slot];
        const bool matched = tag_matches(entry, generation_key_tag, key);
        const bool live = is_live_entry(entry, generation);
        const bool conflict = live != matched;
        const std::uint64_t match_mask = 0U - static_cast<std::uint64_t>(matched);
        const std::uint64_t fresh = generation_seed | (static_cast<std::uint64_t>(key) << kKeyShift);
        slots[slot] = ((entry + 1U) & match_mask) | (fresh & ~match_mask);
        if (conflict) [[unlikely]] {
            slots[slot] = entry;
            static_cast<void>(merge_probe_chain(slots, generation, ProbeRequest{.slot = slot, .key = key}));
        }
    }
    return matches;
}

}  // namespace

class Solution {
public:
    auto numSubmatrixSumTarget(std::vector<std::vector<int>>& matrix, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int row_count = static_cast<int>(matrix.size());
        const int col_count = static_cast<int>(matrix.front().size());
        if (!target_in_range(matrix, target)) {
            return 0;
        }

        // Enumerating row pairs costs rows * (rows + 1) / 2, so keep the smaller side as rows.
        const bool transpose = row_count > col_count;
        const int rows = transpose ? col_count : row_count;
        const int cols = transpose ? row_count : col_count;
        const std::vector<int> column_prefix = build_column_prefix(matrix, rows, cols, transpose);
        const int* prefix_data = column_prefix.data();
        const auto stride = static_cast<std::ptrdiff_t>(cols);

        HashTable table{};
        std::uint32_t generation = 0;
        int total = 0;
        for (int top = 0; top < rows; ++top) {
            const int* top_row = prefix_data + (static_cast<std::ptrdiff_t>(top) * stride);
            for (int bottom = top; bottom < rows; ++bottom) {
                const int* bottom_row = prefix_data + (static_cast<std::ptrdiff_t>(bottom + 1) * stride);
                ++generation;
                if (generation > kMaxGeneration) {
                    table.fill(0);
                    generation = 1;
                }
                if (target == 0) {
                    total += count_zero_target(top_row, bottom_row, cols, table.data(), generation);
                } else {
                    total += count_general_target(top_row, bottom_row, cols, table.data(), generation, TargetSum{.value = target});
                }
            }
        }

        return total;
    }
};
