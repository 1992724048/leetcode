// LeetCode 提交要求单文件，本题解法无法物理拆分（题面固定单一 Solution 类，全部辅助实现
// 需与提交文件同处一文件），文件超过工程 ~800 行阈值属单文件提交约束下的正当例外。
// 定长容量与位打包均由题面约束 board <= 16、hand <= 5 推导：插入后棋盘长度 <= 21、
// 游程数 <= 21，因此游程数组 24 槽足够，手牌计数每色 3 bit（0..5），规范键由
// low/high 两组游程 nibble（4 bit/游程，最多 5 个高位 nibble 共 20 bit）加 20 bit meta
// 组成，40 bit 键与 24 bit 值位宽充足且互不重叠。
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace {

constexpr int color_count = 5;
constexpr int impossible = 1000000000;
constexpr unsigned char unset_label = 255;
constexpr int max_run_slots = 24;
constexpr int single_removal_limit = 5;
constexpr std::uint32_t hand_count_mask = 7U;
constexpr unsigned hand_bits_per_color = 3U;
constexpr int low_run_capacity = 16;
constexpr unsigned run_bits_per_symbol = 4U;
constexpr std::uint64_t run_symbol_mask = 0xFULL;
constexpr std::size_t initial_memo_capacity = 1024;
constexpr std::size_t dirty_extra_capacity = 16;
constexpr unsigned run_count_bits = 5U;
constexpr unsigned meta_shift = 20U;
constexpr unsigned value_shift = 40U;
constexpr std::uint64_t hash_golden = 0x9E3779B97F4A7C15ULL;
constexpr std::uint64_t hash_mix_first = 0xBF58476D1CE4E5B9ULL;
constexpr std::uint64_t hash_mix_second = 0x94D049BB133111EBULL;
constexpr unsigned hash_shift_first = 30U;
constexpr unsigned hash_shift_second = 27U;
constexpr unsigned hash_shift_third = 31U;

// Single unchecked access point for std::array elements (indices are validated by the
// surrounding algorithm); keeps the hot path free of bounds-check branches.
template <typename T, std::size_t Size>
[[nodiscard]] inline auto arr_at(const std::array<T, Size>& arr, int index) -> const T& {
    return arr.data()[index];
}

template <typename T, std::size_t Size>
[[nodiscard]] inline auto arr_at(std::array<T, Size>& arr, int index) -> T& {
    return arr.data()[index];
}

[[nodiscard]] auto color_of(char ball) -> int {
    switch (ball) {
        case 'R':
            return 0;
        case 'Y':
            return 1;
        case 'B':
            return 2;
        case 'G':
            return 3;
        case 'W':
            return 4;
        default:
            return -1;
    }
}

// Run symbol: 2 * color + length, so symbols are 1..10 and 0 marks padding.
// max_run_slots = 24 covers at most 21 runs (board <= 16 after reductions plus <= 5
// inserted balls, and a reduced board never has more runs than balls).
struct Board {
    std::array<std::uint8_t, max_run_slots> sym{};
    int count = 0;
};

[[nodiscard]] inline auto board_sym(const Board& board, int index) -> std::uint8_t {
    return arr_at(board.sym, index);
}

inline void set_board_sym(Board& board, int index, std::uint8_t value) {
    arr_at(board.sym, index) = value;
}

[[nodiscard]] inline auto sym_len1(std::uint8_t sym) -> bool {
    return (static_cast<unsigned>(sym) & 1U) != 0U;
}

[[nodiscard]] inline auto sym_color(std::uint8_t sym) -> int {
    return static_cast<int>((static_cast<unsigned>(sym) - 1U) >> 1U);
}

[[nodiscard]] inline auto sym_len(std::uint8_t sym) -> int {
    return sym_len1(sym) ? 1 : 2;
}

[[nodiscard]] inline auto make_sym(int color, int length) -> std::uint8_t {
    return static_cast<std::uint8_t>((2 * color) + length);
}

[[nodiscard]] inline auto hand_amount(std::uint32_t hand_packed, int color) -> int {
    return static_cast<int>((hand_packed >> (hand_bits_per_color * static_cast<unsigned>(color))) & hand_count_mask);
}

[[nodiscard]] inline auto hand_without(std::uint32_t hand_packed, int color) -> std::uint32_t {
    return hand_packed - (1U << (hand_bits_per_color * static_cast<unsigned>(color)));
}

[[nodiscard]] inline auto hand_total(std::uint32_t hand_packed) -> int {
    int total = 0;
    for (int color = 0; color < color_count; ++color) {
        total += hand_amount(hand_packed, color);
    }
    return total;
}

// Removes a pair run that just became a triple, then resolves cascades.
// delta (when given) accumulates the change of on-board ball counts per color.
inline void remove_run_cascade(Board& board, int run_index, std::array<int, color_count>* delta = nullptr) {
    if (delta != nullptr) {
        arr_at(*delta, sym_color(board_sym(board, run_index))) -= 2;
    }
    for (int index = run_index; index + 1 < board.count; ++index) {
        set_board_sym(board, index, board_sym(board, index + 1));
    }
    --board.count;

    int split = run_index;
    while (split > 0 && split < board.count) {
        const std::uint8_t left_sym = board_sym(board, split - 1);
        const std::uint8_t right_sym = board_sym(board, split);
        const int left_color = sym_color(left_sym);
        if (left_color != sym_color(right_sym)) {
            break;
        }

        const int left_length = sym_len(left_sym);
        const int right_length = sym_len(right_sym);
        if (left_length + right_length < 3) {
            set_board_sym(board, split - 1, make_sym(left_color, 2));
            for (int index = split; index + 1 < board.count; ++index) {
                set_board_sym(board, index, board_sym(board, index + 1));
            }
            --board.count;
            break;
        }

        if (delta != nullptr) {
            arr_at(*delta, left_color) -= left_length + right_length;
        }
        for (int index = split - 1; index + 2 < board.count; ++index) {
            set_board_sym(board, index, board_sym(board, index + 2));
        }
        board.count -= 2;
        --split;
    }
}

inline void split_pair(Board& board, int run_index, int new_color) {
    for (int index = board.count - 1; index > run_index; --index) {
        set_board_sym(board, index + 2, board_sym(board, index));
    }
    const int pair_color = sym_color(board_sym(board, run_index));
    set_board_sym(board, run_index, make_sym(pair_color, 1));
    set_board_sym(board, run_index + 1, make_sym(new_color, 1));
    set_board_sym(board, run_index + 2, make_sym(pair_color, 1));
    board.count += 2;
}

// Whether one extra ball of `color` clears the whole reduced board. The ball has to
// extend the single middle run (which must be a pair), then the cascade consumes
// symmetric pairs of runs.
[[nodiscard]] inline auto can_clear_last(const Board& board, int color) -> bool {
    if (board.count % 2 == 0) {
        return false;
    }
    const int middle = board.count / 2;
    const std::uint8_t middle_sym = board_sym(board, middle);
    if (sym_len1(middle_sym) || sym_color(middle_sym) != color) {
        return false;
    }
    for (int offset = 1; offset <= middle; ++offset) {
        const std::uint8_t left_sym = board_sym(board, middle - offset);
        const std::uint8_t right_sym = board_sym(board, middle + offset);
        if (sym_color(left_sym) != sym_color(right_sym)) {
            return false;
        }
        if (sym_len(left_sym) + sym_len(right_sym) < 3) {
            return false;
        }
    }
    return true;
}

// Extracts the two hand colors (possibly equal) of a two-ball hand.
inline void decode_two_colors(std::uint32_t hand_packed, int& first, int& second) {
    first = -1;
    second = -1;
    for (int color = 0; color < color_count; ++color) {
        const int amount = hand_amount(hand_packed, color);
        if (amount == 0) {
            continue;
        }
        if (first < 0) {
            first = color;
            if (amount >= 2) {
                second = color;
            }
        } else {
            second = color;
        }
    }
}

[[nodiscard]] inline auto hand_possible_counts(const std::array<int, color_count>& counts, std::uint32_t hand_packed) -> bool {
    for (int color = 0; color < color_count; ++color) {
        if (arr_at(counts, color) > 0 && arr_at(counts, color) + hand_amount(hand_packed, color) < 3) {
            return false;
        }
    }
    return true;
}

[[nodiscard]] inline auto hand_colors_possible(const Board& board, std::uint32_t hand_packed) -> bool {
    std::array<int, color_count> counts{};
    for (int run = 0; run < board.count; ++run) {
        const std::uint8_t sym = board_sym(board, run);
        arr_at(counts, sym_color(sym)) += sym_len(sym);
    }
    return hand_possible_counts(counts, hand_packed);
}

// Necessary solvability test for a contiguous range of runs [start, end):
//  - every color in the range needs at least 3 balls (range balls + hand);
//  - a color with at most 5 balls (range balls + hand) can only vanish in a single
//    removal event, so everything between its runs must vanish before it; a cycle of
//    such dependencies is impossible.
// Ranges enclosed between consecutive runs of such a color are checked recursively.
// NOLINTNEXTLINE(readability-function-cognitive-complexity): recursive dependency scan keeps per-segment state local to stay allocation free
[[nodiscard]] auto segment_impossible(const Board& board, int start, int end, std::uint32_t hand_packed) -> bool {
    std::array<int, color_count> segment_counts{};
    std::array<int, color_count> first{};
    std::array<int, color_count> last{};
    first.fill(-1);
    last.fill(-1);
    for (int run = start; run < end; ++run) {
        const std::uint8_t sym = board_sym(board, run);
        const int color = sym_color(sym);
        arr_at(segment_counts, color) += sym_len(sym);
        if (arr_at(first, color) < 0) {
            arr_at(first, color) = run;
        }
        arr_at(last, color) = run;
    }

    std::array<bool, color_count> single{};
    int multi_run_singles = 0;
    for (int color = 0; color < color_count; ++color) {
        if (arr_at(segment_counts, color) == 0) {
            continue;
        }
        const int total = arr_at(segment_counts, color) + hand_amount(hand_packed, color);
        if (total < 3) {
            return true;
        }
        if (total <= single_removal_limit) {
            arr_at(single, color) = true;
            if (arr_at(first, color) != arr_at(last, color)) {
                ++multi_run_singles;
            }
        }
    }

    if (multi_run_singles >= 2) {
        std::array<unsigned, color_count> deps{};
        for (int color = 0; color < color_count; ++color) {
            if (!arr_at(single, color) || arr_at(first, color) == arr_at(last, color)) {
                continue;
            }
            for (int run = arr_at(first, color) + 1; run < arr_at(last, color); ++run) {
                const int other = sym_color(board_sym(board, run));
                if (other != color && arr_at(single, other)) {
                    arr_at(deps, color) |= 1U << static_cast<unsigned>(other);
                }
            }
        }
        for (int step = 0; step < color_count; ++step) {
            for (int color = 0; color < color_count; ++color) {
                if ((arr_at(deps, color) & (1U << static_cast<unsigned>(step))) != 0U) {
                    arr_at(deps, color) |= arr_at(deps, step);
                }
            }
        }
        for (int color = 0; color < color_count; ++color) {
            if ((arr_at(deps, color) & (1U << static_cast<unsigned>(color))) != 0U) {
                return true;
            }
        }
    }

    for (int color = 0; color < color_count; ++color) {
        if (!arr_at(single, color) || arr_at(first, color) == arr_at(last, color)) {
            continue;
        }
        int previous = arr_at(first, color);
        for (int run = previous + 1; run <= arr_at(last, color); ++run) {
            if (sym_color(board_sym(board, run)) != color) {
                continue;
            }
            if (run > previous + 1 && segment_impossible(board, previous + 1, run, hand_packed)) {
                return true;
            }
            previous = run;
        }
    }
    return false;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): pair and inserted symbols occupy fixed positions around the split index
[[nodiscard]] inline auto split_child_sym(const Board& board, int split_index, std::uint8_t pair_one, std::uint8_t other_one, int index) -> std::uint8_t {
    if (index < split_index) {
        return board_sym(board, index);
    }
    if (index == split_index || index == split_index + 2) {
        return pair_one;
    }
    if (index == split_index + 1) {
        return other_one;
    }
    return board_sym(board, index - 2);
}

[[nodiscard]] inline auto split_clears(const Board& board, int split_index, std::uint8_t pair_one, std::uint8_t other_one, int middle) -> bool {
    for (int offset = 1; offset <= middle; ++offset) {
        const std::uint8_t left_sym = split_child_sym(board, split_index, pair_one, other_one, middle - offset);
        const std::uint8_t right_sym = split_child_sym(board, split_index, pair_one, other_one, middle + offset);
        if (sym_color(left_sym) != sym_color(right_sym)) {
            return false;
        }
        if (sym_len(left_sym) + sym_len(right_sym) < 3) {
            return false;
        }
    }
    return true;
}

// First cascade layer whose symmetric neighbour pair would merge (both single runs),
// or -1 when the cascade stops earlier (mismatched colors or board edge).
[[nodiscard]] inline auto find_merge_layer(const Board& board, int run) -> int {
    int layer = 1;
    for (;;) {
        const int left = run - layer;
        const int right = run + layer;
        if (left < 0 || right >= board.count) {
            return -1;
        }
        const std::uint8_t left_sym = board_sym(board, left);
        const std::uint8_t right_sym = board_sym(board, right);
        if (sym_color(left_sym) != sym_color(right_sym)) {
            return -1;
        }
        if (sym_len(left_sym) + sym_len(right_sym) < 3) {
            return layer;
        }
        ++layer;
    }
}

// Even run count: only extending a pair can lead to an odd child. Returns 0 when no
// move clears the board within the two remaining insertions.
[[nodiscard]] inline auto eval_hand2_even_moves(const Board& board, int first, int second) -> int {
    const int count = board.count;
    for (int run = 0; run < count; ++run) {
        const std::uint8_t sym = board_sym(board, run);
        if (sym_len1(sym)) {
            continue;
        }
        const int color = sym_color(sym);
        if (color != first && color != second) {
            continue;
        }
        if (find_merge_layer(board, run) >= 0) {
            continue;
        }
        const int remaining = (color == first) ? second : first;
        Board child = board;
        remove_run_cascade(child, run);
        if (child.count == 0) {
            return 1;
        }
        if (can_clear_last(child, remaining)) {
            return 2;
        }
    }
    return 0;
}

struct MiddlePairAnalysis {
    bool color_mismatch = false;
    int bad_length_pairs = 0;
    int bad_pair_color = -1;
};

// Scans the symmetric run pairs around the middle run of an odd-length board.
[[nodiscard]] inline auto analyze_middle_pairs(const Board& board, int middle) -> MiddlePairAnalysis {
    MiddlePairAnalysis info;
    for (int offset = 1; offset <= middle; ++offset) {
        const std::uint8_t left_sym = board_sym(board, middle - offset);
        const std::uint8_t right_sym = board_sym(board, middle + offset);
        if (sym_color(left_sym) != sym_color(right_sym)) {
            info.color_mismatch = true;
            break;
        }
        if (sym_len(left_sym) + sym_len(right_sym) < 3) {
            ++info.bad_length_pairs;
            info.bad_pair_color = sym_color(left_sym);
        }
    }
    return info;
}

// Extending a single run (length 1 -> 2) can only help the middle run itself or the
// single symmetric pair whose length sum is short of 3. Returns 0, 1 or 2.
[[nodiscard]] inline auto eval_single_extensions(std::uint8_t middle_sym, const MiddlePairAnalysis& info, int first, int second) -> int {
    const bool middle_is_pair = !sym_len1(middle_sym);
    const int middle_color = sym_color(middle_sym);
    if (middle_is_pair && info.bad_length_pairs == 0 && (middle_color == first || middle_color == second)) {
        return 1;
    }
    if (sym_len1(middle_sym) && first == second && first == middle_color && info.bad_length_pairs == 0) {
        return 2;
    }
    if (middle_is_pair && info.bad_length_pairs == 1) {
        bool extend_fixes_pair = false;
        if (first == second) {
            extend_fixes_pair = (first == middle_color && info.bad_pair_color == first);
        } else {
            extend_fixes_pair = (first == middle_color && info.bad_pair_color == second)
                || (second == middle_color && info.bad_pair_color == first);
        }
        if (extend_fixes_pair) {
            return 2;
        }
    }
    return 0;
}

[[nodiscard]] inline auto build_merge_child(const Board& board, int run, int merge_layer) -> Board {
    Board child;
    int out = 0;
    const int prefix_end = run - merge_layer;
    for (int index = 0; index < prefix_end; ++index) {
        set_board_sym(child, out, board_sym(board, index));
        ++out;
    }
    set_board_sym(child, out, make_sym(sym_color(board_sym(board, run - merge_layer)), 2));
    ++out;
    for (int index = run + merge_layer + 1; index < board.count; ++index) {
        set_board_sym(child, out, board_sym(board, index));
        ++out;
    }
    child.count = out;
    return child;
}

// Odd run count: extending a pair removes it, and an odd child only survives when the
// cascade merges two single runs. Returns 0 or 2.
[[nodiscard]] inline auto eval_hand2_merge_moves(const Board& board, int first, int second) -> int {
    const int count = board.count;
    for (int run = 0; run < count; ++run) {
        const std::uint8_t sym = board_sym(board, run);
        if (sym_len1(sym)) {
            continue;
        }
        const int color = sym_color(sym);
        if (color != first && color != second) {
            continue;
        }
        const int merge_layer = find_merge_layer(board, run);
        if (merge_layer < 0) {
            continue;
        }
        const int remaining = (color == first) ? second : first;
        const Board child = build_merge_child(board, run, merge_layer);
        if (can_clear_last(child, remaining)) {
            return 2;
        }
    }
    return 0;
}

[[nodiscard]] inline auto used_color_for_remaining(int first, int second, int remaining) -> int {
    if (first == second) {
        return remaining;
    }
    return (remaining == first) ? second : first;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): range bounds, used color and child middle are positional at the single call site
[[nodiscard]] inline auto split_side_clears(const Board& board, int split_begin, int split_end, int used, int child_middle) -> bool {
    const std::uint8_t other_one = make_sym(used, 1);
    for (int run = split_begin; run <= split_end; ++run) {
        const std::uint8_t sym = board_sym(board, run);
        if (sym_len1(sym)) {
            continue;
        }
        if (sym_color(sym) == used) {
            continue;
        }
        const auto pair_one = static_cast<std::uint8_t>(sym - 1U);
        if (split_clears(board, run, pair_one, other_one, child_middle)) {
            return true;
        }
    }
    return false;
}

// Splitting a pair yields a child whose middle must be parent run middle-1 (split on
// the left side) or middle+1 (split on the right side). Returns 0 or 2.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): hand colors and middle index are positional from eval_hand2_fast
[[nodiscard]] inline auto eval_hand2_split_moves(const Board& board, int first, int second, int middle) -> int {
    const int count = board.count;
    const int child_middle = middle + 1;
    for (int center_side = 0; center_side < 2; ++center_side) {
        const int center_index = (center_side == 0) ? (middle - 1) : (middle + 1);
        if (center_index < 0 || center_index >= count) {
            continue;
        }
        const std::uint8_t center_sym = board_sym(board, center_index);
        if (sym_len1(center_sym)) {
            continue;
        }
        const int remaining = sym_color(center_sym);
        if (remaining != first && remaining != second) {
            continue;
        }
        const int used = used_color_for_remaining(first, second, remaining);
        const int split_begin = (center_side == 0) ? 0 : (middle + 2);
        const int split_end = (center_side == 0) ? (middle - 2) : (count - 1);
        if (split_side_clears(board, split_begin, split_end, used, child_middle)) {
            return 2;
        }
    }
    return 0;
}

// Fast structural evaluator for a two-ball hand (answer 1 already ruled out and
// hand_possible_counts holds).
[[nodiscard]] auto eval_hand2_fast(const Board& board, std::uint32_t hand_packed) -> int {
    int first = 0;
    int second = 0;
    decode_two_colors(hand_packed, first, second);
    const int count = board.count;

    if (count % 2 == 0) {
        const int even_result = eval_hand2_even_moves(board, first, second);
        return (even_result != 0) ? even_result : impossible;
    }

    const int middle = count / 2;
    const std::uint8_t middle_sym = board_sym(board, middle);
    const MiddlePairAnalysis info = analyze_middle_pairs(board, middle);
    if (!info.color_mismatch) {
        const int single_result = eval_single_extensions(middle_sym, info, first, second);
        if (single_result != 0) {
            return single_result;
        }
    }
    const int merge_result = eval_hand2_merge_moves(board, first, second);
    if (merge_result != 0) {
        return merge_result;
    }
    const int split_result = eval_hand2_split_moves(board, first, second, middle);
    if (split_result != 0) {
        return split_result;
    }
    return impossible;
}

// Evaluates a reduced board with exactly two balls left in hand.
[[nodiscard]] inline auto eval_hand2(const Board& board, std::uint32_t hand_packed) -> int {
    int first = 0;
    int second = 0;
    decode_two_colors(hand_packed, first, second);
    if (can_clear_last(board, first) || can_clear_last(board, second)) {
        return 1;
    }
    if (!hand_colors_possible(board, hand_packed)) {
        return impossible;
    }
    return eval_hand2_fast(board, hand_packed);
}

// Whether one insertion of any ball still in hand clears the whole reduced board.
[[nodiscard]] inline auto base_clear1(const Board& board, std::uint32_t hand_packed) -> bool {
    if (board.count % 2 == 0) {
        return false;
    }
    const int middle = board.count / 2;
    const std::uint8_t middle_sym = board_sym(board, middle);
    if (sym_len1(middle_sym)) {
        return false;
    }
    const int color = sym_color(middle_sym);
    if (hand_amount(hand_packed, color) == 0) {
        return false;
    }
    for (int offset = 1; offset <= middle; ++offset) {
        const std::uint8_t left_sym = board_sym(board, middle - offset);
        const std::uint8_t right_sym = board_sym(board, middle + offset);
        if (sym_color(left_sym) != sym_color(right_sym)) {
            return false;
        }
        if (sym_len(left_sym) + sym_len(right_sym) < 3) {
            return false;
        }
    }
    return true;
}

// Whether the board can be cleared with at most two insertions taken from a hand that
// may still hold more than two balls.
// NOLINTNEXTLINE(readability-function-cognitive-complexity): enumerates the three insertion kinds over all runs in one allocation-free loop
[[nodiscard]] auto search_budget2_raw(const Board& board, std::uint32_t hand_packed, const std::array<int, color_count>* known_counts = nullptr) -> bool {
    if (base_clear1(board, hand_packed)) {
        return true;
    }
    std::array<int, color_count> local_counts{};
    const std::array<int, color_count>* counts_ptr = known_counts;
    if (counts_ptr == nullptr) {
        for (int run = 0; run < board.count; ++run) {
            const std::uint8_t sym = board_sym(board, run);
            arr_at(local_counts, sym_color(sym)) += sym_len(sym);
        }
        counts_ptr = &local_counts;
    }
    if (!hand_possible_counts(*counts_ptr, hand_packed)) {
        return false;
    }
    for (int run = 0; run < board.count; ++run) {
        const std::uint8_t sym = board_sym(board, run);
        const int color = sym_color(sym);
        if (sym_len(sym) == 1) {
            if (hand_amount(hand_packed, color) == 0) {
                continue;
            }
            Board child = board;
            set_board_sym(child, run, static_cast<std::uint8_t>(sym + 1U));
            if (base_clear1(child, hand_without(hand_packed, color))) {
                return true;
            }
            continue;
        }
        if (hand_amount(hand_packed, color) != 0) {
            Board child = board;
            remove_run_cascade(child, run);
            if (child.count == 0) {
                return true;
            }
            if (base_clear1(child, hand_without(hand_packed, color))) {
                return true;
            }
        }
        for (int other = 0; other < color_count; ++other) {
            if (other == color || hand_amount(hand_packed, other) == 0) {
                continue;
            }
            Board split_child = board;
            split_pair(split_child, run, other);
            if (base_clear1(split_child, hand_without(hand_packed, other))) {
                return true;
            }
        }
    }
    return false;
}

// Packed run nibbles (4 bit per run): runs 0..15 in low_bits, runs 16..20 in
// high_bits, so at most 21 runs fit in 84 bits.
struct Packed {
    std::uint64_t low_bits = 0;
    std::uint64_t high_bits = 0;
};

struct CanonState {
    Board board;
    Packed packed;
    std::uint32_t hand_packed = 0;
};

struct Canonizer {
    std::array<unsigned char, color_count> map{};
    std::array<unsigned char, color_count> off{};

    [[nodiscard]] auto pack_direction(const Board& board, bool reverse, const std::array<unsigned char, color_count>& raw_hand, Packed& out_packed) -> std::uint32_t {
        map.fill(unset_label);
        std::uint64_t low_bits = 0;
        std::uint64_t high_bits = 0;
        unsigned next_label = 0;
        const int count = board.count;
        for (int position = 0; position < count; ++position) {
            const int index = reverse ? (count - 1 - position) : position;
            const std::uint8_t sym = board_sym(board, index);
            const int old_color = sym_color(sym);
            unsigned label = arr_at(map, old_color);
            if (label == unset_label) {
                label = next_label;
                ++next_label;
                arr_at(map, old_color) = static_cast<unsigned char>(label);
            }
            const unsigned new_sym = (2U * label) + static_cast<unsigned>(sym_len(sym));
            if (position < low_run_capacity) {
                low_bits |= static_cast<std::uint64_t>(new_sym)
                    << (run_bits_per_symbol * static_cast<unsigned>(position));
            } else {
                high_bits |= static_cast<std::uint64_t>(new_sym)
                    << (run_bits_per_symbol * static_cast<unsigned>(position - low_run_capacity));
            }
        }
        out_packed.low_bits = low_bits;
        out_packed.high_bits = high_bits;

        std::uint32_t hand_packed = 0;
        int off_count = 0;
        for (int color = 0; color < color_count; ++color) {
            const unsigned label = arr_at(map, color);
            if (label != unset_label) {
                hand_packed |= static_cast<std::uint32_t>(arr_at(raw_hand, color)) << (hand_bits_per_color * label);
            } else {
                arr_at(off, off_count) = arr_at(raw_hand, color);
                ++off_count;
            }
        }

        for (int position = 1; position < off_count; ++position) {
            const unsigned char value = arr_at(off, position);
            int target = position - 1;
            while (target >= 0 && arr_at(off, target) < value) {
                arr_at(off, target + 1) = arr_at(off, target);
                --target;
            }
            arr_at(off, target + 1) = value;
        }

        for (int position = 0; position < off_count; ++position) {
            hand_packed |= static_cast<std::uint32_t>(arr_at(off, position))
                << (hand_bits_per_color * (next_label + static_cast<unsigned>(position)));
        }

        return hand_packed;
    }

    [[nodiscard]] auto canonicalize(const Board& board, std::uint32_t raw_hand_packed) -> CanonState {
        std::array<unsigned char, color_count> raw_hand{};
        for (int color = 0; color < color_count; ++color) {
            arr_at(raw_hand, color) = static_cast<unsigned char>(hand_amount(raw_hand_packed, color));
        }

        Packed forward_packed;
        Packed reverse_packed;
        const std::uint32_t forward_hand = pack_direction(board, false, raw_hand, forward_packed);
        const std::uint32_t reverse_hand = pack_direction(board, true, raw_hand, reverse_packed);

        const bool reverse_wins = (reverse_packed.high_bits < forward_packed.high_bits)
            || (reverse_packed.high_bits == forward_packed.high_bits && reverse_packed.low_bits < forward_packed.low_bits)
            || (reverse_packed.high_bits == forward_packed.high_bits && reverse_packed.low_bits == forward_packed.low_bits
                && reverse_hand < forward_hand);

        CanonState result;
        result.hand_packed = reverse_wins ? reverse_hand : forward_hand;
        result.packed = reverse_wins ? reverse_packed : forward_packed;
        result.board.count = board.count;
        for (int position = 0; position < board.count; ++position) {
            const std::uint8_t sym = (position < low_run_capacity)
                ? static_cast<std::uint8_t>((result.packed.low_bits
                    >> (run_bits_per_symbol * static_cast<unsigned>(position))) & run_symbol_mask)
                : static_cast<std::uint8_t>((result.packed.high_bits
                    >> (run_bits_per_symbol * static_cast<unsigned>(position - low_run_capacity))) & run_symbol_mask);
            set_board_sym(result.board, position, sym);
        }
        return result;
    }
};

// key40 = packed.high_bits (20 bits: runs 16..20) | meta << 20, where meta is 20 bits:
// low 5 bits run count (<= 21), next 15 bits hand counts (3 bits per color, 0..5).
// high_meta packs key40 in bits 0..39 and value+1 in bits 40..46; 0 marks an empty slot
// (valid states always have a non-empty board, hence a non-zero run count).
struct MemoEntry {
    std::uint64_t low_bits = 0;
    std::uint64_t high_meta = 0;
};

struct FlatMemo {
    std::vector<MemoEntry> entries;
    std::vector<std::uint32_t> dirty;
    std::size_t mask = 0;
    std::size_t used = 0;

    static constexpr std::uint64_t key_mask = (1ULL << value_shift) - 1ULL;

    void init(std::size_t capacity) {
        std::size_t cap = 1;
        while (cap < capacity) {
            cap <<= 1U;
        }
        entries.assign(cap, MemoEntry{});
        dirty.clear();
        dirty.reserve((cap / 2) + dirty_extra_capacity);
        mask = cap - 1;
        used = 0;
    }

    void reset_dirty() {
        for (const std::uint32_t index : dirty) {
            entries[index] = MemoEntry{};
        }
        dirty.clear();
        used = 0;
    }

    [[nodiscard]] static auto hash_key(std::uint64_t low_bits, std::uint64_t key40) -> std::uint64_t {
        std::uint64_t hash = low_bits ^ (key40 * hash_golden);
        hash ^= hash >> hash_shift_first;
        hash *= hash_mix_first;
        hash ^= hash >> hash_shift_second;
        hash *= hash_mix_second;
        hash ^= hash >> hash_shift_third;
        return hash;
    }

    void grow() {
        const std::size_t old_cap = entries.size();
        std::vector<MemoEntry> old_entries;
        old_entries.swap(entries);
        init(old_cap == 0 ? initial_memo_capacity : old_cap * 2);
        for (const MemoEntry& old : old_entries) {
            if (old.high_meta == 0) {
                continue;
            }
            insert_raw(old.low_bits, old.high_meta & key_mask, old.high_meta >> value_shift);
        }
    }

    void insert_raw(std::uint64_t low_bits, std::uint64_t key40, std::uint64_t stored) {
        std::size_t slot = static_cast<std::size_t>(hash_key(low_bits, key40)) & mask;
        while (entries[slot].high_meta != 0) {
            slot = (slot + 1) & mask;
        }
        entries[slot].low_bits = low_bits;
        entries[slot].high_meta = key40 | (stored << value_shift);
        dirty.push_back(static_cast<std::uint32_t>(slot));
        ++used;
    }

    [[nodiscard]] auto find(std::uint64_t low_bits, std::uint64_t key40) const -> int {
        std::size_t slot = static_cast<std::size_t>(hash_key(low_bits, key40)) & mask;
        for (;;) {
            const MemoEntry& entry = entries[slot];
            if (entry.high_meta == 0) {
                return -1;
            }
            if (entry.low_bits == low_bits && (entry.high_meta & key_mask) == key40) {
                return static_cast<int>(entry.high_meta >> value_shift) - 1;
            }
            slot = (slot + 1) & mask;
        }
    }

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): key halves packed by the caller in fixed order
    void store(std::uint64_t low_bits, std::uint64_t key40, int value) {
        if ((used + 1) * 2 >= entries.size()) {
            grow();
        }
        std::size_t slot = static_cast<std::size_t>(hash_key(low_bits, key40)) & mask;
        const auto stored = static_cast<std::uint64_t>(value) + 1ULL;
        for (;;) {
            MemoEntry& entry = entries[slot];
            if (entry.high_meta == 0) {
                entry.low_bits = low_bits;
                entry.high_meta = key40 | (stored << value_shift);
                dirty.push_back(static_cast<std::uint32_t>(slot));
                ++used;
                return;
            }
            if (entry.low_bits == low_bits && (entry.high_meta & key_mask) == key40) {
                entry.high_meta = key40 | (stored << value_shift);
                return;
            }
            slot = (slot + 1) & mask;
        }
    }
};

class GameSolver {
public:
    // NOLINTNEXTLINE(readability-function-cognitive-complexity,bugprone-easily-swappable-parameters): input parsing and iterative deepening stages are sequentially independent; both strings come from the template
    [[nodiscard]] auto find_min_step(const std::string& board_text, const std::string& hand_text) -> int {
        memo.init(initial_memo_capacity);

        std::array<unsigned char, color_count> raw_hand{};
        for (const char ball : hand_text) {
            const int index = color_of(ball);
            if (index >= 0) {
                ++arr_at(raw_hand, index);
            }
        }
        std::uint32_t hand_packed = 0;
        for (int color = 0; color < color_count; ++color) {
            hand_packed |= static_cast<std::uint32_t>(arr_at(raw_hand, color))
                << (hand_bits_per_color * static_cast<unsigned>(color));
        }

        // Initial board has <= 16 balls (fits the shared max_run_slots scratch buffer).
        std::array<unsigned char, max_run_slots> cells{};
        int length = 0;
        for (const char ball : board_text) {
            const int index = color_of(ball);
            if (index >= 0) {
                arr_at(cells, length) = static_cast<unsigned char>(index);
                ++length;
            }
        }
        bool changed = true;
        while (changed) {
            changed = false;
            int out = 0;
            int begin = 0;
            while (begin < length) {
                int end = begin + 1;
                while (end < length && arr_at(cells, end) == arr_at(cells, begin)) {
                    ++end;
                }
                if (end - begin >= 3) {
                    changed = true;
                } else {
                    for (int index = begin; index < end; ++index) {
                        arr_at(cells, out) = arr_at(cells, index);
                        ++out;
                    }
                }
                begin = end;
            }
            length = out;
        }

        if (length == 0) {
            return 0;
        }

        Board board;
        int begin = 0;
        while (begin < length) {
            int end = begin + 1;
            while (end < length && arr_at(cells, end) == arr_at(cells, begin)) {
                ++end;
            }
            set_board_sym(board, board.count, make_sym(arr_at(cells, begin), end - begin));
            ++board.count;
            begin = end;
        }

        const int total_hand = hand_total(hand_packed);
        if (total_hand == 0) {
            return -1;
        }
        if (base_clear1(board, hand_packed)) {
            return 1;
        }
        if (total_hand == 1) {
            return -1;
        }
        if (total_hand == 2) {
            const int answer = eval_hand2(board, hand_packed);
            return (answer >= impossible) ? -1 : answer;
        }
        if (search_budget2_raw(board, hand_packed)) {
            return 2;
        }

        const CanonState initial = canon.canonicalize(board, hand_packed);
        for (int limit = 3; limit <= total_hand; ++limit) {
            memo.reset_dirty();
            if (bounded_search(initial, total_hand, total_hand - limit)) {
                return limit;
            }
        }
        return -1;
    }

private:
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): positional child state values come from a single call site
    [[nodiscard]] auto search_child_bounded(const Board& child, std::uint32_t next_hand, int next_total, int extra, const std::array<int, color_count>& child_counts) -> bool {
        const int next_budget = next_total - extra;
        if (next_budget <= 0) {
            return false;
        }
        if (next_budget == 1) {
            return base_clear1(child, next_hand);
        }
        if (next_budget == 2) {
            if (next_total == 2) {
                if (base_clear1(child, next_hand)) {
                    return true;
                }
                if (!hand_possible_counts(child_counts, next_hand)) {
                    return false;
                }
                return eval_hand2_fast(child, next_hand) < impossible;
            }
            return search_budget2_raw(child, next_hand, &child_counts);
        }
        if (!hand_possible_counts(child_counts, next_hand)) {
            return false;
        }
        if (segment_impossible(child, 0, child.count, next_hand)) {
            return false;
        }
        const CanonState child_state = canon.canonicalize(child, next_hand);
        return bounded_search(child_state, next_total, extra);
    }

    // NOLINTNEXTLINE(readability-function-cognitive-complexity): loop and move bookkeeping kept together for the bounded transposition search
    [[nodiscard]] auto bounded_search(const CanonState& state, int hand_total_value, int extra) -> bool {
        const Board& board = state.board;
        const std::uint32_t hand_packed = state.hand_packed;
        const int budget = hand_total_value - extra;
        if (budget <= 0) {
            return false;
        }
        if (budget < 3) {
            if (base_clear1(board, hand_packed)) {
                return true;
            }
            if (budget == 1) {
                return false;
            }
            if (hand_total_value == 2) {
                return eval_hand2(board, hand_packed) < impossible;
            }
            return search_budget2_raw(board, hand_packed);
        }

        const std::uint32_t meta = static_cast<std::uint32_t>(board.count) | (hand_packed << run_count_bits);
        const std::uint64_t key40 = state.packed.high_bits | (static_cast<std::uint64_t>(meta) << meta_shift);
        const int cached = memo.find(state.packed.low_bits, key40);
        if (cached >= 0) {
            return cached != 0;
        }

        if (segment_impossible(board, 0, board.count, hand_packed)) {
            memo.store(state.packed.low_bits, key40, 0);
            return false;
        }
        if (base_clear1(board, hand_packed)) {
            memo.store(state.packed.low_bits, key40, 1);
            return true;
        }

        const int next_total = hand_total_value - 1;
        std::array<int, color_count> base_counts{};
        for (int run = 0; run < board.count; ++run) {
            const std::uint8_t run_sym = board_sym(board, run);
            arr_at(base_counts, sym_color(run_sym)) += sym_len(run_sym);
        }
        for (int run = 0; run < board.count; ++run) {
            const std::uint8_t sym = board_sym(board, run);
            const int color = sym_color(sym);
            if (hand_amount(hand_packed, color) != 0) {
                const std::uint32_t next_hand = hand_without(hand_packed, color);
                Board child = board;
                std::array<int, color_count> child_counts = base_counts;
                if (sym_len(sym) == 1) {
                    set_board_sym(child, run, static_cast<std::uint8_t>(sym + 1U));
                    arr_at(child_counts, color) += 1;
                } else {
                    remove_run_cascade(child, run, &child_counts);
                }
                const bool solved = (child.count == 0)
                    ? true
                    : search_child_bounded(child, next_hand, next_total, extra, child_counts);
                if (solved) {
                    memo.store(state.packed.low_bits, key40, 1);
                    return true;
                }
            }

            if (sym_len(sym) == 2) {
                for (int other = 0; other < color_count; ++other) {
                    if (other == color || hand_amount(hand_packed, other) == 0) {
                        continue;
                    }
                    Board child = board;
                    split_pair(child, run, other);
                    std::array<int, color_count> child_counts = base_counts;
                    arr_at(child_counts, other) += 1;
                    const bool solved = search_child_bounded(child, hand_without(hand_packed, other), next_total, extra, child_counts);
                    if (solved) {
                        memo.store(state.packed.low_bits, key40, 1);
                        return true;
                    }
                }
            }
        }

        memo.store(state.packed.low_bits, key40, 0);
        return false;
    }

    Canonizer canon;
    FlatMemo memo;
};

}  // namespace

class Solution {
public:
    auto findMinStep(std::string board, std::string hand) -> int {  // NOLINT(bugprone-easily-swappable-parameters,performance-unnecessary-value-param): LeetCode template fixes the parameter types
        return solver_.find_min_step(board, hand);
    }

private:
    GameSolver solver_;
};
