#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#define STICKERS_HAS_SSE2 1  // NOLINT(cppcoreguidelines-macro-usage): feature test macro selects the SSE2 code path in preprocessor conditionals
#include <emmintrin.h>
#else
#define STICKERS_HAS_SSE2 0  // NOLINT(cppcoreguidelines-macro-usage): feature test macro selects the SSE2 code path in preprocessor conditionals
#endif

namespace {

constexpr int max_letters = 15;
constexpr int max_stickers = 50;
constexpr int max_state_count = static_cast<int>(1U << static_cast<unsigned int>(max_letters));
constexpr int max_bound_sets = 4;
constexpr int max_value = 15;
constexpr int byte_lanes = 16;
constexpr int half_lanes = byte_lanes / 2;
constexpr unsigned int byte_bits = 8;
constexpr int alphabet_size = 26;
constexpr std::size_t popcount_table_size = 256;
constexpr std::uint32_t byte_mask = 0xFFU;
constexpr std::uint64_t guard_bits = 0x8080808080808080ULL;

template <typename Index>
constexpr auto index_of(const Index value) -> std::size_t {
    return static_cast<std::size_t>(value);
}

template <typename Value, std::size_t Capacity>
struct FixedArray {
    Value values[Capacity];  // NOLINT(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): fixed-capacity stack storage; callers pass only validated slot indices

    constexpr auto operator[](const std::size_t index) -> Value& {
        return values[index];  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index,clang-analyzer-security.ArrayBound): callers pass bounded state indices; checked access would add branches to hot loops
    }

    constexpr auto operator[](const std::size_t index) const -> const Value& {
        return values[index];  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index,clang-analyzer-security.ArrayBound): callers pass bounded state indices; checked access would add branches to hot loops
    }

    [[nodiscard]] constexpr auto begin() -> Value* {
        return values;
    }

    [[nodiscard]] constexpr auto data() -> Value* {
        return values;
    }

    [[nodiscard]] constexpr auto data() const -> const Value* {
        return values;
    }

    constexpr auto fill(const Value& value) -> void {
        std::fill_n(values, Capacity, value);
    }
};

constexpr auto make_popcount_table() -> FixedArray<std::uint8_t, popcount_table_size> {
    FixedArray<std::uint8_t, popcount_table_size> table{};
    for (std::size_t value = 1; value < popcount_table_size; ++value) {
        table[value] = static_cast<std::uint8_t>(table[value >> 1U] + static_cast<std::uint8_t>(value & 1U));
    }
    return table;
}

inline constexpr auto popcount_table = make_popcount_table();

[[nodiscard]] constexpr auto popcount16(const std::uint32_t value) -> int {
    return static_cast<int>(popcount_table[index_of(value & byte_mask)]) + static_cast<int>(popcount_table[index_of((value >> byte_bits) & byte_mask)]);
}

[[nodiscard]] constexpr auto masked_popcount(const std::uint16_t left, const std::uint16_t right) -> int {
    return popcount16(static_cast<std::uint32_t>(left) & static_cast<std::uint32_t>(right));
}

constexpr auto make_ceil_table() -> FixedArray<FixedArray<std::uint8_t, byte_lanes>, byte_lanes> {
    FixedArray<FixedArray<std::uint8_t, byte_lanes>, byte_lanes> table{};
    for (int value = 0; value <= max_value; ++value) {
        for (int divisor = 1; divisor <= max_value; ++divisor) {
            table[index_of(value)][index_of(divisor)] = static_cast<std::uint8_t>((value + divisor - 1) / divisor);
        }
    }
    return table;
}

inline constexpr auto ceil_table = make_ceil_table();

[[nodiscard]] constexpr auto bytes_at_most(const std::uint64_t left, const std::uint64_t right) -> bool {
    return ((((right | guard_bits) - left) & guard_bits) == guard_bits);
}

[[nodiscard]] constexpr auto letter_index(const char letter_char) -> int {
    return static_cast<unsigned char>(letter_char) - static_cast<unsigned char>('a');
}

#if STICKERS_HAS_SSE2

auto load_vector(const void* source, __m128i& target) -> void {
    std::memcpy(&target, source, sizeof(__m128i));
}

auto store_vector(const __m128i& source, void* target) -> void {
    std::memcpy(target, &source, sizeof(__m128i));
}

#endif

struct TargetShape {
    FixedArray<int, alphabet_size> slot_of{};
    FixedArray<std::uint8_t, max_letters> caps{};
    int distinct = 0;
};

auto analyze_target(const std::string& target, TargetShape& shape) -> void {
    shape.slot_of.fill(-1);
    for (const char letter_char : target) {
        const int letter = letter_index(letter_char);
        const int slot = shape.slot_of[index_of(letter)];
        if (slot < 0) {
            shape.slot_of[index_of(letter)] = shape.distinct;
            shape.caps[index_of(shape.distinct)] = 1;
            ++shape.distinct;
        } else {
            ++shape.caps[index_of(slot)];
        }
    }
}

// Solver for targets whose letters are all distinct: states are bitmasks of remaining letters.
struct DistinctSolver {
    int letter_count = 0;
    int state_count = 1;
    int bound_set_count = 0;
    FixedArray<std::uint16_t, max_stickers> kept_masks{};
    FixedArray<int, max_letters> candidate_count{};
    FixedArray<int, max_letters> letter_order{};
    FixedArray<FixedArray<std::uint16_t, max_stickers>, max_letters> candidates{};
    FixedArray<std::uint16_t, max_bound_sets> bound_masks{};
    FixedArray<FixedArray<std::uint8_t, byte_lanes>, max_bound_sets> bound_value{};
    FixedArray<std::uint8_t, max_state_count> memo;

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): bounds lookup takes a state mask and a pruning limit from a single call site
    [[nodiscard]] auto reaches_bound(const std::uint16_t need, const int threshold) const -> bool {
        for (int set_index = 0; set_index < bound_set_count; ++set_index) {
            const int count = masked_popcount(need, bound_masks[index_of(set_index)]);
            const int bound_hit = bound_value[index_of(set_index)][index_of(count)];
            if (bound_hit >= threshold) {
                return true;
            }
        }
        return false;
    }

    [[nodiscard]] auto full_bound(const std::uint16_t need) const -> int {
        int result = 0;
        for (int set_index = 0; set_index < bound_set_count; ++set_index) {
            const int count = masked_popcount(need, bound_masks[index_of(set_index)]);
            result = std::max(result, static_cast<int>(bound_value[index_of(set_index)][index_of(count)]));
        }
        return result;
    }

    [[nodiscard]] static constexpr auto has_letter(const std::uint16_t mask, const int letter) -> bool {
        return (static_cast<std::uint32_t>(mask) & (1U << static_cast<unsigned int>(letter))) != 0U;
    }

    [[nodiscard]] static constexpr auto remove_letters(const std::uint16_t mask, const std::uint16_t covered) -> std::uint16_t {
        return static_cast<std::uint16_t>(static_cast<std::uint32_t>(mask) & ~static_cast<std::uint32_t>(covered));
    }

    auto solve(const std::uint16_t need) -> int {
        if (need == 0) {
            return 0;
        }
        const int cached = memo[index_of(need)];
        if (cached != 0) {
            return cached - 1;
        }

        int pivot = -1;
        for (int order_index = 0; order_index < letter_count; ++order_index) {
            const int letter = letter_order[index_of(order_index)];
            if (has_letter(need, letter)) {
                pivot = letter;
                break;
            }
        }

        int best = popcount16(need);
        const int lowest = full_bound(need);
        if (best == lowest) {
            memo[index_of(need)] = static_cast<std::uint8_t>(best + 1);
            return best;
        }
        int threshold = best - 1;
        const int count = candidate_count[index_of(pivot)];
        const auto& candidate_row = candidates[index_of(pivot)];
        for (int candidate_index = 0; candidate_index < count; ++candidate_index) {
            const std::uint16_t next_need = remove_letters(need, candidate_row[index_of(candidate_index)]);
            if (next_need == 0) {
                memo[index_of(need)] = 2;
                return 1;
            }
            int value = memo[index_of(next_need)];
            if (value == 0) {
                if (reaches_bound(next_need, threshold)) {
                    continue;
                }
                value = solve(next_need) + 1;
            }
            if (value < best) {
                best = value;
                threshold = best - 1;
                if (best == lowest) {
                    break;
                }
            }
        }

        memo[index_of(need)] = static_cast<std::uint8_t>(best + 1);
        return best;
    }
};

auto collect_distinct_masks(const std::vector<std::string>& stickers, const TargetShape& shape, FixedArray<std::uint16_t, max_stickers>& raw_masks, FixedArray<std::uint8_t, max_stickers>& raw_pops, FixedArray<int, byte_lanes>& bucket_sizes) -> int {
    int raw_count = 0;
    std::uint32_t union_mask = 0;
    for (const std::string& sticker : stickers) {
        std::uint32_t mask = 0;
        for (const char letter_char : sticker) {
            const int slot = shape.slot_of[index_of(letter_index(letter_char))];
            if (slot >= 0) {
                mask |= 1U << static_cast<unsigned int>(slot);
            }
        }
        if (mask == 0) {
            continue;
        }
        const int pop = popcount16(mask);
        raw_masks[index_of(raw_count)] = static_cast<std::uint16_t>(mask);
        raw_pops[index_of(raw_count)] = static_cast<std::uint8_t>(pop);
        ++raw_count;
        union_mask |= mask;
        ++bucket_sizes[index_of(pop)];
    }
    const std::uint32_t full_mask = (1U << static_cast<unsigned int>(shape.distinct)) - 1U;
    if (union_mask != full_mask) {
        return -1;
    }
    return raw_count;
}

auto sort_masks_by_popcount(const FixedArray<std::uint16_t, max_stickers>& raw_masks, const FixedArray<std::uint8_t, max_stickers>& raw_pops, const int raw_count, const FixedArray<int, byte_lanes>& bucket_sizes, FixedArray<std::uint16_t, max_stickers>& sorted_masks) -> void {
    FixedArray<int, byte_lanes> bucket_offsets{};
    int running = 0;
    for (int pop = max_value; pop >= 1; --pop) {
        bucket_offsets[index_of(pop)] = running;
        running += bucket_sizes[index_of(pop)];
    }
    for (int raw_index = 0; raw_index < raw_count; ++raw_index) {
        const int pop = raw_pops[index_of(raw_index)];
        sorted_masks[index_of(bucket_offsets[index_of(pop)])] = raw_masks[index_of(raw_index)];
        ++bucket_offsets[index_of(pop)];
    }
}

auto dedupe_masks(const FixedArray<std::uint16_t, max_stickers>& sorted_masks, const int raw_count, FixedArray<std::uint16_t, max_stickers>& kept_masks) -> int {
    int kept = 0;
    for (int raw_index = 0; raw_index < raw_count; ++raw_index) {
        const std::uint16_t mask = sorted_masks[index_of(raw_index)];
        bool dominated = false;
        for (int kept_index = 0; kept_index < kept; ++kept_index) {
            if (DistinctSolver::remove_letters(mask, kept_masks[index_of(kept_index)]) == 0) {
                dominated = true;
                break;
            }
        }
        if (!dominated) {
            kept_masks[index_of(kept)] = mask;
            ++kept;
        }
    }
    return kept;
}

auto build_distinct_candidates(DistinctSolver& solver, const int kept, FixedArray<FixedArray<std::uint8_t, max_stickers>, max_letters>& candidate_ids) -> void {
    for (int letter = 0; letter < solver.letter_count; ++letter) {
        solver.letter_order[index_of(letter)] = letter;
        solver.candidate_count[index_of(letter)] = 0;
    }
    for (int kept_index = 0; kept_index < kept; ++kept_index) {
        const std::uint16_t mask = solver.kept_masks[index_of(kept_index)];
        std::uint32_t remaining = mask;
        while (remaining != 0U) {
            const int letter = std::countr_zero(remaining);
            remaining &= remaining - 1U;
            const int slot = solver.candidate_count[index_of(letter)];
            solver.candidates[index_of(letter)][index_of(slot)] = mask;
            candidate_ids[index_of(letter)][index_of(slot)] = static_cast<std::uint8_t>(kept_index);
            solver.candidate_count[index_of(letter)] = slot + 1;
        }
    }
    std::sort(solver.letter_order.begin(), solver.letter_order.begin() + solver.letter_count, [&solver](const int left, const int right) -> bool {
        return solver.candidate_count[index_of(left)] < solver.candidate_count[index_of(right)];
    });
}

auto select_distinct_bound_sets(DistinctSolver& solver, const FixedArray<FixedArray<std::uint8_t, max_stickers>, max_letters>& candidate_ids) -> void {
    FixedArray<std::uint8_t, max_stickers> cover_accum{};
    FixedArray<std::uint16_t, max_letters> family_masks;
    FixedArray<int, max_letters> family_covers;
    FixedArray<int, max_letters> family_values;
    std::uint16_t cumulative = 0;
    int previous_best_cover = 0;
    for (int subset_size = 1; subset_size <= solver.letter_count; ++subset_size) {
        const int letter = solver.letter_order[index_of(subset_size - 1)];
        cumulative = static_cast<std::uint16_t>(static_cast<std::uint32_t>(cumulative) | (1U << static_cast<unsigned int>(letter)));
        int best_cover = previous_best_cover;
        const int count = solver.candidate_count[index_of(letter)];
        for (int id_index = 0; id_index < count; ++id_index) {
            const int kept_index = candidate_ids[index_of(letter)][index_of(id_index)];
            const int cover = ++cover_accum[index_of(kept_index)];
            best_cover = std::max(best_cover, cover);
        }
        previous_best_cover = best_cover;
        family_masks[index_of(subset_size - 1)] = cumulative;
        family_covers[index_of(subset_size - 1)] = best_cover;
        family_values[index_of(subset_size - 1)] = static_cast<int>(ceil_table[index_of(subset_size)][index_of(best_cover)]);
    }

    FixedArray<int, max_letters> pick_order;
    for (int letter = 0; letter < solver.letter_count; ++letter) {
        pick_order[index_of(letter)] = letter;
    }
    std::sort(pick_order.begin(), pick_order.begin() + solver.letter_count, [&family_values](const int left, const int right) -> bool {
        const int left_value = family_values[index_of(left)];
        const int right_value = family_values[index_of(right)];
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left > right;
    });
    solver.bound_set_count = std::min(max_bound_sets, solver.letter_count);
    for (int set_index = 0; set_index < solver.bound_set_count; ++set_index) {
        const int source = pick_order[index_of(set_index)];
        solver.bound_masks[index_of(set_index)] = family_masks[index_of(source)];
        const int cover = family_covers[index_of(source)];
        for (int value = 0; value <= max_value; ++value) {
            solver.bound_value[index_of(set_index)][index_of(value)] = ceil_table[index_of(value)][index_of(cover)];
        }
        solver.bound_value[index_of(set_index)][0] = 0;
    }
}

auto solve_distinct(const std::vector<std::string>& stickers, const TargetShape& shape) -> int {
    const int letter_count = shape.distinct;
    const int state_count = static_cast<int>(1U << static_cast<unsigned int>(letter_count));
    FixedArray<std::uint16_t, max_stickers> raw_masks;
    FixedArray<std::uint8_t, max_stickers> raw_pops;
    FixedArray<int, byte_lanes> bucket_sizes{};
    const int raw_count = collect_distinct_masks(stickers, shape, raw_masks, raw_pops, bucket_sizes);
    if (raw_count < 0) {
        return -1;
    }
    FixedArray<std::uint16_t, max_stickers> sorted_masks;
    sort_masks_by_popcount(raw_masks, raw_pops, raw_count, bucket_sizes, sorted_masks);

    DistinctSolver solver;
    solver.letter_count = letter_count;
    solver.state_count = state_count;
    const int kept = dedupe_masks(sorted_masks, raw_count, solver.kept_masks);
    FixedArray<FixedArray<std::uint8_t, max_stickers>, max_letters> candidate_ids;
    build_distinct_candidates(solver, kept, candidate_ids);
    select_distinct_bound_sets(solver, candidate_ids);

    std::fill_n(solver.memo.begin(), state_count, std::uint8_t{0});
    solver.memo[0] = 1;
    return solver.solve(static_cast<std::uint16_t>(state_count - 1));
}

struct StickerProfile {
    FixedArray<std::uint8_t, byte_lanes> row{};
    std::uint64_t low = 0;
    std::uint64_t high = 0;
    int total = 0;
};

struct CountSolver {
    int distinct = 0;
    int state_count = 1;
    FixedArray<int, max_letters> weights{};
    FixedArray<int, max_letters> candidate_count{};
    FixedArray<int, max_letters> letter_order{};
    FixedArray<FixedArray<std::uint8_t, max_stickers>, max_letters> candidates{};
    FixedArray<FixedArray<std::uint8_t, byte_lanes>, max_stickers> profile_rows{};
    FixedArray<std::uint8_t, byte_lanes> sum_bound{};
    FixedArray<FixedArray<std::uint8_t, byte_lanes>, max_letters> letter_bound{};
    FixedArray<std::uint8_t, max_state_count> memo;
#if STICKERS_HAS_SSE2
    alignas(byte_lanes) FixedArray<__m128i, max_stickers> profile_vec;
    alignas(byte_lanes) __m128i weight_lo{};
    alignas(byte_lanes) __m128i weight_hi{};

    [[nodiscard]] static auto horizontal_sum(const __m128i value) -> int {
        const __m128i zero = _mm_setzero_si128();
        const __m128i sad = _mm_sad_epu8(value, zero);
        return _mm_cvtsi128_si32(_mm_add_epi64(sad, _mm_srli_si128(sad, half_lanes)));
    }

    [[nodiscard]] auto dot_index(const __m128i value) const -> int {
        const __m128i zero = _mm_setzero_si128();
        const __m128i low = _mm_madd_epi16(_mm_unpacklo_epi8(value, zero), weight_lo);
        const __m128i high = _mm_madd_epi16(_mm_unpackhi_epi8(value, zero), weight_hi);
        __m128i part = _mm_add_epi32(low, high);
        part = _mm_add_epi32(part, _mm_srli_si128(part, half_lanes));
        part = _mm_add_epi32(part, _mm_srli_si128(part, 4));
        return _mm_cvtsi128_si32(part);
    }
#endif

    [[nodiscard]] auto lower_estimate(const FixedArray<std::uint8_t, byte_lanes>& need, const int need_sum) const -> int {
        int estimate = sum_bound[index_of(need_sum)];
        for (int letter = 0; letter < distinct; ++letter) {
            const int candidate = letter_bound[index_of(letter)][need[index_of(letter)]];
            estimate = std::max(estimate, candidate);
        }
        if (estimate == 0) {
            estimate = 1;
        }
        return estimate;
    }

#if STICKERS_HAS_SSE2
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): recursive kernel keeps state index together with its encoded vector halves from one call site
    auto solve(const int state_index, const std::uint64_t low_bits, const std::uint64_t high_bits) -> int {
        if (state_index == 0) {
            return 0;
        }
        const int cached = memo[index_of(state_index)];
        if (cached != 0) {
            return cached - 1;
        }

        const __m128i need = _mm_set_epi64x(static_cast<long long>(high_bits), static_cast<long long>(low_bits));
        FixedArray<std::uint8_t, byte_lanes> need_bytes;
        store_vector(need, need_bytes.data());
        int pivot = -1;
        for (int order_index = 0; order_index < distinct; ++order_index) {
            const int letter = letter_order[index_of(order_index)];
            if (need_bytes[index_of(letter)] > 0) {
                pivot = letter;
                break;
            }
        }

        int need_sum = 0;
        for (int letter = 0; letter < distinct; ++letter) {
            need_sum += need_bytes[index_of(letter)];
        }
        int best = need_sum;
        const int lowest = lower_estimate(need_bytes, need_sum);
        if (best == lowest) {
            memo[index_of(state_index)] = static_cast<std::uint8_t>(best + 1);
            return best;
        }

        const int count = candidate_count[index_of(pivot)];
        const auto& candidate_row = candidates[index_of(pivot)];
        for (int candidate_index = 0; candidate_index < count; ++candidate_index) {
            const auto profile_index = index_of(candidate_row[index_of(candidate_index)]);
            const __m128i next_need = _mm_subs_epu8(need, profile_vec[profile_index]);
            const int next_sum = horizontal_sum(next_need);
            if (next_sum == 0) {
                memo[index_of(state_index)] = 2;
                return 1;
            }
            if (1 + static_cast<int>(sum_bound[index_of(next_sum)]) >= best) {
                continue;
            }
            const int next_index = dot_index(next_need);
            int value = memo[index_of(next_index)];
            if (value == 0) {
                const auto next_low = static_cast<std::uint64_t>(_mm_cvtsi128_si64(next_need));
                const auto next_high = static_cast<std::uint64_t>(_mm_cvtsi128_si64(_mm_srli_si128(next_need, half_lanes)));
                value = solve(next_index, next_low, next_high) + 1;
            }
            if (value < best) {
                best = value;
                if (best == lowest) {
                    break;
                }
            }
        }

        memo[index_of(state_index)] = static_cast<std::uint8_t>(best + 1);
        return best;
    }
#else
    auto solve(const int state_index, const FixedArray<std::uint8_t, byte_lanes>& need_bytes) -> int {
        if (state_index == 0) {
            return 0;
        }
        const int cached = memo[index_of(state_index)];
        if (cached != 0) {
            return cached - 1;
        }

        int pivot = -1;
        for (int order_index = 0; order_index < distinct; ++order_index) {
            const int letter = letter_order[index_of(order_index)];
            if (need_bytes[index_of(letter)] > 0) {
                pivot = letter;
                break;
            }
        }

        int need_sum = 0;
        for (int letter = 0; letter < distinct; ++letter) {
            need_sum += need_bytes[index_of(letter)];
        }
        int best = need_sum;
        const int lowest = lower_estimate(need_bytes, need_sum);
        if (best == lowest) {
            memo[index_of(state_index)] = static_cast<std::uint8_t>(best + 1);
            return best;
        }

        const int count = candidate_count[index_of(pivot)];
        const auto& candidate_row = candidates[index_of(pivot)];
        for (int candidate_index = 0; candidate_index < count; ++candidate_index) {
            const auto& profile = profile_rows[candidate_row[index_of(candidate_index)]];
            FixedArray<std::uint8_t, byte_lanes> next_need;
            int next_sum = 0;
            int next_index = 0;
            for (int letter = 0; letter < distinct; ++letter) {
                const int value = std::max(static_cast<int>(need_bytes[index_of(letter)]) - static_cast<int>(profile[index_of(letter)]), 0);
                next_need[index_of(letter)] = static_cast<std::uint8_t>(value);
                next_sum += value;
                next_index += value * weights[index_of(letter)];
            }
            if (next_sum == 0) {
                memo[index_of(state_index)] = 2;
                return 1;
            }
            if (1 + static_cast<int>(sum_bound[index_of(next_sum)]) >= best) {
                continue;
            }
            int value = memo[index_of(next_index)];
            if (value == 0) {
                value = solve(next_index, next_need) + 1;
            }
            if (value < best) {
                best = value;
                if (best == lowest) {
                    break;
                }
            }
        }

        memo[index_of(state_index)] = static_cast<std::uint8_t>(best + 1);
        return best;
    }
#endif
};

auto fill_profile(const std::string& sticker, const TargetShape& shape, StickerProfile& profile) -> int {
    for (const char letter_char : sticker) {
        const int slot = shape.slot_of[index_of(letter_index(letter_char))];
        if (slot < 0) {
            continue;
        }
        auto& count = profile.row[index_of(slot)];
        if (count < shape.caps[index_of(slot)]) {
            ++count;
        }
    }
    int total = 0;
    for (int letter = 0; letter < shape.distinct; ++letter) {
        total += profile.row[index_of(letter)];
    }
    return total;
}

[[nodiscard]] auto is_duplicate_profile(const FixedArray<StickerProfile, max_stickers>& profiles, const int profile_count, const StickerProfile& candidate) -> bool {
    for (int existing = 0; existing < profile_count; ++existing) {
        if (profiles[index_of(existing)].low == candidate.low && profiles[index_of(existing)].high == candidate.high) {
            return true;
        }
    }
    return false;
}

auto collect_profiles(const std::vector<std::string>& stickers, const TargetShape& shape, FixedArray<StickerProfile, max_stickers>& profiles) -> int {
    int profile_count = 0;
    std::uint32_t union_mask = 0;
    for (const std::string& sticker : stickers) {
        StickerProfile current{};
        current.total = fill_profile(sticker, shape, current);
        if (current.total == 0) {
            continue;
        }
        for (int letter = 0; letter < shape.distinct; ++letter) {
            if (current.row[index_of(letter)] > 0) {
                union_mask |= 1U << static_cast<unsigned int>(letter);
            }
        }
        std::memcpy(&current.low, current.row.data(), sizeof(current.low));
        std::memcpy(&current.high, current.row.data() + half_lanes, sizeof(current.high));
        if (is_duplicate_profile(profiles, profile_count, current)) {
            continue;
        }
        profiles[index_of(profile_count)] = current;
        ++profile_count;
    }
    const std::uint32_t full_mask = (1U << static_cast<unsigned int>(shape.distinct)) - 1U;
    if (union_mask != full_mask) {
        return -1;
    }
    return profile_count;
}

[[nodiscard]] auto is_dominated_profile(const FixedArray<StickerProfile, max_stickers>& profiles, const int candidate_index) -> bool {
    const StickerProfile& target = profiles[index_of(candidate_index)];
    for (int other_index = 0; other_index < candidate_index; ++other_index) {
        const StickerProfile& other = profiles[index_of(other_index)];
        if (other.total == target.total) {
            break;
        }
        if (bytes_at_most(target.low, other.low) && bytes_at_most(target.high, other.high)) {
            return true;
        }
    }
    return false;
}

auto prune_profiles(FixedArray<StickerProfile, max_stickers>& profiles, const int profile_count) -> int {
    std::sort(profiles.begin(), profiles.begin() + profile_count, [](const StickerProfile& left, const StickerProfile& right) -> bool {
        return left.total > right.total;
    });
    FixedArray<bool, max_stickers> dominated{};
    for (int candidate_index = 0; candidate_index < profile_count; ++candidate_index) {
        dominated[index_of(candidate_index)] = is_dominated_profile(profiles, candidate_index);
    }
    int final_count = 0;
    for (int candidate_index = 0; candidate_index < profile_count; ++candidate_index) {
        if (dominated[index_of(candidate_index)]) {
            continue;
        }
        if (final_count != candidate_index) {
            profiles[index_of(final_count)] = profiles[index_of(candidate_index)];
        }
        ++final_count;
    }
    return final_count;
}

auto configure_weights(CountSolver& solver, const TargetShape& shape) -> void {
    for (int letter = 0; letter < shape.distinct; ++letter) {
        solver.weights[index_of(letter)] = solver.state_count;
        solver.state_count *= static_cast<int>(shape.caps[index_of(letter)]) + 1;
    }
}

auto load_profile_table(CountSolver& solver, const TargetShape& shape, const FixedArray<StickerProfile, max_stickers>& profiles, const int final_count, FixedArray<int, max_letters>& max_letter_cover) -> int {
    for (int profile_index = 0; profile_index < final_count; ++profile_index) {
        const StickerProfile& profile = profiles[index_of(profile_index)];
        solver.profile_rows[index_of(profile_index)] = profile.row;
        for (int letter = 0; letter < shape.distinct; ++letter) {
            max_letter_cover[index_of(letter)] = std::max(max_letter_cover[index_of(letter)], static_cast<int>(profile.row[index_of(letter)]));
        }
#if STICKERS_HAS_SSE2
        load_vector(profile.row.data(), solver.profile_vec[index_of(profile_index)]);
#endif
    }
    return std::max(profiles[0].total, 1);
}

auto configure_bound_tables(CountSolver& solver, const TargetShape& shape, const FixedArray<int, max_letters>& max_letter_cover, const int max_total_cover) -> void {
    for (int value = 0; value <= max_value; ++value) {
        solver.sum_bound[index_of(value)] = ceil_table[index_of(value)][index_of(max_total_cover)];
    }
    solver.sum_bound[0] = 0;
    for (int letter = 0; letter < shape.distinct; ++letter) {
        const int cover = std::max(max_letter_cover[index_of(letter)], 1);
        for (int value = 0; value <= max_value; ++value) {
            solver.letter_bound[index_of(letter)][index_of(value)] = ceil_table[index_of(value)][index_of(cover)];
        }
    }
}

auto configure_general_candidates(CountSolver& solver, const TargetShape& shape, const int final_count) -> void {
    for (int letter = 0; letter < shape.distinct; ++letter) {
        solver.letter_order[index_of(letter)] = letter;
        solver.candidate_count[index_of(letter)] = 0;
    }
    for (int profile_index = 0; profile_index < final_count; ++profile_index) {
        for (int letter = 0; letter < shape.distinct; ++letter) {
            if (solver.profile_rows[index_of(profile_index)][index_of(letter)] > 0) {
                auto& row = solver.candidates[index_of(letter)];
                const int slot = solver.candidate_count[index_of(letter)];
                row[index_of(slot)] = static_cast<std::uint8_t>(profile_index);
                solver.candidate_count[index_of(letter)] = slot + 1;
            }
        }
    }
    std::sort(solver.letter_order.begin(), solver.letter_order.begin() + shape.distinct, [&solver](const int left, const int right) -> bool {
        return solver.candidate_count[index_of(left)] < solver.candidate_count[index_of(right)];
    });
}

#if STICKERS_HAS_SSE2
auto prepare_weight_vectors(CountSolver& solver) -> void {
    FixedArray<std::int16_t, half_lanes> weight_low{};
    FixedArray<std::int16_t, half_lanes> weight_high{};
    for (int letter = 0; letter < half_lanes; ++letter) {
        if (letter < solver.distinct) {
            weight_low[index_of(letter)] = static_cast<std::int16_t>(solver.weights[index_of(letter)]);
        }
        if (letter + half_lanes < solver.distinct) {
            weight_high[index_of(letter)] = static_cast<std::int16_t>(solver.weights[index_of(letter + half_lanes)]);
        }
    }
    load_vector(weight_low.data(), solver.weight_lo);
    load_vector(weight_high.data(), solver.weight_hi);
}
#endif

auto solve_general(const std::vector<std::string>& stickers, const TargetShape& shape) -> int {
    FixedArray<StickerProfile, max_stickers> profiles;
    const int collected = collect_profiles(stickers, shape, profiles);
    if (collected < 0) {
        return -1;
    }
    const int final_count = prune_profiles(profiles, collected);

    CountSolver solver;
    solver.distinct = shape.distinct;
    configure_weights(solver, shape);
    FixedArray<int, max_letters> max_letter_cover{};
    const int max_total_cover = load_profile_table(solver, shape, profiles, final_count, max_letter_cover);
    configure_bound_tables(solver, shape, max_letter_cover, max_total_cover);
    configure_general_candidates(solver, shape, final_count);

    std::fill_n(solver.memo.begin(), solver.state_count, std::uint8_t{0});
    solver.memo[0] = 1;

    FixedArray<std::uint8_t, byte_lanes> full_need{};
    for (int letter = 0; letter < shape.distinct; ++letter) {
        full_need[index_of(letter)] = shape.caps[index_of(letter)];
    }

#if STICKERS_HAS_SSE2
    prepare_weight_vectors(solver);
    __m128i full_vector = _mm_setzero_si128();
    load_vector(full_need.data(), full_vector);
    const auto full_low = static_cast<std::uint64_t>(_mm_cvtsi128_si64(full_vector));
    const auto full_high = static_cast<std::uint64_t>(_mm_cvtsi128_si64(_mm_srli_si128(full_vector, half_lanes)));
    return solver.solve(solver.state_count - 1, full_low, full_high);
#else
    return solver.solve(solver.state_count - 1, full_need);
#endif
}

}  // namespace

class Solution {
public:
    auto minStickers(std::vector<std::string>& stickers, std::string target) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        if (target.empty()) {
            return 0;
        }
        TargetShape shape;
        analyze_target(target, shape);
        const int target_length = static_cast<int>(target.size());
        if (shape.distinct == target_length) {
            return solve_distinct(stickers, shape);
        }
        return solve_general(stickers, shape);
    }
};
