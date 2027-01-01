#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

// NOLINTBEGIN(cppcoreguidelines-pro-bounds-constant-array-index): fixed-size kMax* tables are indexed by bounded state indices (< 2^12) and value slots (< 12); checked access would add branches to the hot DP loops
namespace {

constexpr std::size_t kMaxCount = 12;
constexpr std::size_t kMaxMask = std::size_t{1} << kMaxCount;
constexpr std::size_t kMaxLayerStates = 1024;  // at most C(12, 6) = 924 sub-multisets per layer
constexpr std::size_t kRowSlots = 16;
constexpr std::size_t kRowAlignBytes = 32;
constexpr std::size_t kStateWordBits = 64;
constexpr std::size_t kStateWordShift = 6;
constexpr std::uint32_t kStateWordMask = 63U;
constexpr unsigned kNibbleBits = 4;
constexpr std::uint64_t kNibbleMask = 0xFU;

auto is_square(std::int64_t value) -> bool {
    const auto root = static_cast<std::int64_t>(std::sqrt(static_cast<double>(value)));
    return root * root == value;
}

struct Problem {
    std::array<std::int32_t, kMaxCount> values{};
    std::array<std::uint8_t, kMaxCount> copies{};
    std::array<std::uint32_t, kMaxCount> adj{};
    std::array<std::uint32_t, kMaxCount> strides{};
    std::uint32_t state_count = 1;
    std::size_t distinct = 0;
    std::size_t count = 0;
};

auto compress_values(const std::vector<int>& nums) -> Problem {
    Problem problem;
    problem.count = nums.size();
    for (const int value : nums) {
        if (problem.distinct == 0 || problem.values[problem.distinct - 1] != value) {
            problem.values[problem.distinct] = value;
            problem.copies[problem.distinct] = 1;
            ++problem.distinct;
        } else {
            ++problem.copies[problem.distinct - 1];
        }
    }
    return problem;
}

// Adjacency over distinct values; the diagonal marks a self-loop (two copies of the value sum to a square).
auto build_value_adjacency(Problem& problem) -> void {
    for (std::size_t i = 0; i < problem.distinct; ++i) {
        if (problem.copies[i] > 1 && is_square(static_cast<std::int64_t>(problem.values[i]) * 2)) {
            problem.adj[i] |= 1U << i;
        }
        for (std::size_t j = i + 1; j < problem.distinct; ++j) {
            if (is_square(static_cast<std::int64_t>(problem.values[i]) + problem.values[j])) {
                problem.adj[i] |= 1U << j;
                problem.adj[j] |= 1U << i;
            }
        }
    }
}

// Any valid permutation induces a Hamiltonian path in the value graph, so disconnection rules it out.
auto is_connected(const Problem& problem) -> bool {
    const auto full = static_cast<std::uint32_t>((std::size_t{1} << problem.distinct) - 1);
    std::uint32_t reached = 1;
    std::uint32_t frontier = 1;
    while (frontier != 0) {
        std::uint32_t expanded = 0;
        for (std::uint32_t bits = frontier; bits != 0; bits &= bits - 1) {
            expanded |= problem.adj[std::countr_zero(bits)];
        }
        frontier = expanded & ~reached;
        reached |= frontier;
    }
    return reached == full;
}

// Copies of a value without a self-loop must be separated by other elements.
auto has_unseparable_copies(const Problem& problem) -> bool {
    for (std::size_t i = 0; i < problem.distinct; ++i) {
        if (problem.copies[i] > 1 && (problem.adj[i] & (1U << i)) == 0
            && problem.copies[i] > problem.count - problem.copies[i] + 1) {
            return true;
        }
    }
    return false;
}

// Exact answers for connected all-distinct graphs that are paths or simple cycles; nullopt otherwise.
auto distinct_shortcut(const Problem& problem) -> std::optional<int> {
    std::uint32_t degree_sum = 0;
    std::size_t degree_one = 0;
    std::size_t degree_two = 0;
    for (std::size_t i = 0; i < problem.distinct; ++i) {
        const auto degree = static_cast<std::uint32_t>(std::popcount(problem.adj[i]));
        degree_sum += degree;
        if (degree == 1) {
            ++degree_one;
        }
        if (degree == 2) {
            ++degree_two;
        }
    }
    if (degree_one > 2) {
        return 0;
    }
    degree_sum /= 2;
    if (degree_sum == problem.distinct - 1) {
        return 2;
    }
    if (degree_sum == problem.distinct && degree_two == problem.distinct) {
        return 2 * static_cast<int>(problem.distinct);
    }
    return std::nullopt;
}

template <bool kHasDuplicates>
struct HalfTables {  // NOLINT(cppcoreguidelines-pro-type-member-init): DP tables are zeroed lazily per touched state; eager zero-init would memset ~260 KB per call
    alignas(kRowAlignBytes) std::array<std::array<std::uint16_t, kRowSlots>, kMaxMask> ways;
    std::array<std::uint16_t, kMaxMask> lasts;
    std::array<std::uint64_t, kMaxMask / kStateWordBits> seen{};
    std::array<std::array<std::uint16_t, kMaxLayerStates>, 2> layer_index;
    std::array<std::array<std::uint16_t, kMaxLayerStates>, 2> layer_avail;
    std::array<std::array<std::uint64_t, kMaxLayerStates>, 2> layer_packed;
    std::size_t current_layer = 0;
    std::size_t current_size = 0;
};

template <bool kHasDuplicates>
auto seed_layer(const Problem& problem, HalfTables<kHasDuplicates>& tables) -> void {
    const auto value_full = static_cast<std::uint32_t>((std::size_t{1} << problem.distinct) - 1);
    tables.current_layer = 0;
    tables.current_size = 0;
    for (std::size_t slot = 0; slot < problem.distinct; ++slot) {
        const auto index = problem.strides[slot];
        tables.ways[index].fill(0);
        tables.ways[index][slot] = 1;
        tables.lasts[index] = static_cast<std::uint16_t>(1U << slot);
        tables.seen[index >> kStateWordShift] |= std::uint64_t{1} << (index & kStateWordMask);
        std::uint32_t avail = value_full & ~(1U << slot);
        if constexpr (kHasDuplicates) {
            if (problem.copies[slot] > 1) {
                avail = value_full;
            }
            tables.layer_packed[0][tables.current_size] = std::uint64_t{1} << (kNibbleBits * slot);
        }
        tables.layer_index[0][tables.current_size] = static_cast<std::uint16_t>(index);
        tables.layer_avail[0][tables.current_size] = static_cast<std::uint16_t>(avail);
        ++tables.current_size;
    }
}

template <bool kHasDuplicates>
auto advance_layer(const Problem& problem, HalfTables<kHasDuplicates>& tables) -> void {
    const std::size_t next_layer = tables.current_layer ^ std::size_t{1};
    std::size_t next_size = 0;
    for (std::size_t entry = 0; entry < tables.current_size; ++entry) {
        const auto index = static_cast<std::uint32_t>(tables.layer_index[tables.current_layer][entry]);
        const auto avail = static_cast<std::uint32_t>(tables.layer_avail[tables.current_layer][entry]);
        std::uint64_t packed = 0;
        if constexpr (kHasDuplicates) {
            packed = tables.layer_packed[tables.current_layer][entry];
        }
        const auto& row = tables.ways[index];
        for (std::uint32_t ending = tables.lasts[index]; ending != 0; ending &= ending - 1) {
            const auto last = static_cast<unsigned>(std::countr_zero(ending));
            const auto current = static_cast<std::int32_t>(row[last]);
            for (std::uint32_t candidates = problem.adj[last] & avail; candidates != 0; candidates &= candidates - 1) {
                const auto next = static_cast<unsigned>(std::countr_zero(candidates));
                const auto child = index + problem.strides[next];
                const std::uint64_t child_flag = std::uint64_t{1} << (child & kStateWordMask);
                if ((tables.seen[child >> kStateWordShift] & child_flag) == 0) {
                    tables.seen[child >> kStateWordShift] |= child_flag;
                    tables.ways[child].fill(0);
                    tables.lasts[child] = 0;
                    std::uint32_t child_avail = avail & ~(1U << next);
                    if constexpr (kHasDuplicates) {
                        const std::uint64_t child_packed = packed + (std::uint64_t{1} << (kNibbleBits * next));
                        if (((child_packed >> (kNibbleBits * next)) & kNibbleMask) < problem.copies[next]) {
                            child_avail = avail;
                        }
                        tables.layer_packed[next_layer][next_size] = child_packed;
                    }
                    tables.layer_index[next_layer][next_size] = static_cast<std::uint16_t>(child);
                    tables.layer_avail[next_layer][next_size] = static_cast<std::uint16_t>(child_avail);
                    ++next_size;
                }
                tables.ways[child][next] = static_cast<std::uint16_t>(tables.ways[child][next] + current);
                tables.lasts[child] = static_cast<std::uint16_t>(tables.lasts[child] | (1U << next));
            }
        }
    }
    tables.current_layer = next_layer;
    tables.current_size = next_size;
}

template <bool kHasDuplicates>
auto join_halves(const Problem& problem, const HalfTables<kHasDuplicates>& tables) -> int {
    const auto full_state = problem.state_count - 1;
    std::int64_t total = 0;
    for (std::size_t entry = 0; entry < tables.current_size; ++entry) {
        const auto index = static_cast<std::uint32_t>(tables.layer_index[tables.current_layer][entry]);
        const auto other = full_state - index;
        if ((tables.seen[other >> kStateWordShift] & (std::uint64_t{1} << (other & kStateWordMask))) == 0) {
            continue;
        }
        for (std::uint32_t ending = tables.lasts[index]; ending != 0; ending &= ending - 1) {
            const auto last = static_cast<unsigned>(std::countr_zero(ending));
            const auto left_count = static_cast<std::int32_t>(tables.ways[index][last]);
            for (std::uint32_t partners = problem.adj[last] & tables.lasts[other]; partners != 0; partners &= partners - 1) {
                const auto next = static_cast<unsigned>(std::countr_zero(partners));
                total += static_cast<std::int64_t>(left_count) * tables.ways[other][next];
            }
        }
    }
    return static_cast<int>(total);
}

/*! @brief Counts squareful permutations by splitting each sequence at the middle.
 *  @param problem Compressed values, multiplicity, adjacency and mixed-radix strides.
 *  @return Number of distinct squareful permutations.
 *  @note A state index holds at most 2^12 = 4096 states and a layer at most C(12, 6) = 924
 *        states; per-state counts never exceed 6! = 720 (each half sequence has length <= 6),
 *        so 16-bit counters suffice. */
template <bool kHasDuplicates>
auto meet_in_middle(const Problem& problem) -> int {
    HalfTables<kHasDuplicates> tables;
    seed_layer(problem, tables);
    const std::size_t high = problem.count - (problem.count / 2);
    // Grow the prefix DP until the larger half is fully covered.
    for (std::size_t size = 1; size < high; ++size) {
        advance_layer(problem, tables);
    }
    // Join each first-half state with its complementary second-half state across the middle edge.
    return join_halves(problem, tables);
}

}  // namespace

class Solution {
public:
    auto numSquarefulPerms(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (nums.empty() || nums.size() > kMaxCount) {
            return 0;
        }
        if (nums.size() == 1) {
            return 1;
        }
        std::ranges::sort(nums);

        Problem problem = compress_values(nums);
        if (problem.distinct == 1) {
            return is_square(static_cast<std::int64_t>(problem.values[0]) * 2) ? 1 : 0;
        }
        build_value_adjacency(problem);
        if (!is_connected(problem) || has_unseparable_copies(problem)) {
            return 0;
        }
        for (std::size_t i = 0; i < problem.distinct; ++i) {
            problem.strides[i] = problem.state_count;
            problem.state_count *= static_cast<std::uint32_t>(problem.copies[i]) + 1;
        }

        if (problem.distinct == problem.count) {
            if (const auto shortcut = distinct_shortcut(problem); shortcut.has_value()) {
                return *shortcut;
            }
            return meet_in_middle<false>(problem);
        }
        return meet_in_middle<true>(problem);
    }
};

// NOLINTEND(cppcoreguidelines-pro-bounds-constant-array-index)

