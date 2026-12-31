#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

enum class MemoState : std::uint8_t {
    Unknown = 0U,
    Lose = 1U,
    Win = 2U,
};

constexpr std::uint32_t kStateBits = 2U;
constexpr std::uint32_t kStatesPerWord = 16U;
constexpr std::uint32_t kStateMask = (1U << kStateBits) - 1U;
constexpr std::uint32_t kMaxBlockedThreshold = 19U;
constexpr std::uint32_t kWordBits = 32U;

// Blocked-game memo keys span 2^19 states: for every threshold t in [1, 19]
// the playable subset satisfies 0 < small_mask < 2^(t-1), so mapping
// (small_mask, t) onto key = (2^(t-1) - 1) + small_mask is injective.
constexpr std::size_t kBlockedStateCount = std::size_t{1} << kMaxBlockedThreshold;
constexpr std::size_t kBlockedWords = kBlockedStateCount / kStatesPerWord;

// Bits for values 1..threshold-1 (threshold stays within [1, 19] at runtime).
[[nodiscard]] constexpr auto low_mask(std::uint32_t threshold) -> std::uint32_t {
    if (threshold <= 1U) {
        return 0U;
    }
    if (threshold > kWordBits) {
        return ~0U;
    }
    return (1U << (threshold - 1U)) - 1U;
}

// Memo table layout: words [0, kBlockedWords) hold the blocked-game memo,
// words [kBlockedWords, ...) hold the available-mask memo, so a single pointer
// reaches both tables.
[[nodiscard]] auto read_state(const std::uint32_t* table, std::size_t word_base, std::uint32_t key) -> MemoState {
    const std::uint32_t shift = (key & (kStatesPerWord - 1U)) * kStateBits;
    return static_cast<MemoState>((table[word_base + (key >> 4U)] >> shift) & kStateMask);
}

auto write_state(std::uint32_t* table, std::size_t word_base, std::uint32_t key, MemoState state) -> void {
    // A slot is written at most once (only after read_state reported Unknown),
    // so OR-ing the state bits in avoids a read-modify-write mask.
    const std::uint32_t shift = (key & (kStatesPerWord - 1U)) * kStateBits;
    table[word_base + (key >> 4U)] |= static_cast<std::uint32_t>(state) << shift;
}

[[nodiscard]] auto blocked_child_loses(std::uint32_t* table, std::uint32_t small_mask, int threshold, std::uint32_t bit, int pick) -> bool;

[[nodiscard]] auto blocked_can_win(std::uint32_t* table, std::uint32_t small_mask, int threshold) -> bool {
    const std::uint32_t key = low_mask(static_cast<std::uint32_t>(threshold)) + small_mask;
    const MemoState cached = read_state(table, 0U, key);
    if (cached != MemoState::Unknown) {
        return cached == MemoState::Win;
    }

    const int max_pick = std::bit_width(small_mask);
    const std::uint32_t max_bit = std::bit_floor(small_mask);
    if (blocked_child_loses(table, small_mask, threshold, max_bit, max_pick)) {
        write_state(table, 0U, key, MemoState::Win);
        return true;
    }

    for (std::uint32_t candidates = small_mask ^ max_bit; candidates != 0U;) {
        const std::uint32_t bit = candidates & (~candidates + 1U);
        const int pick = std::countr_zero(candidates) + 1;
        candidates ^= bit;
        if (blocked_child_loses(table, small_mask, threshold, bit, pick)) {
            write_state(table, 0U, key, MemoState::Win);
            return true;
        }
    }

    write_state(table, 0U, key, MemoState::Lose);
    return false;
}

[[nodiscard]] auto blocked_child_loses(std::uint32_t* table, std::uint32_t small_mask, int threshold, std::uint32_t bit, int pick) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): internal (table, small_mask, threshold, bit, pick) call contract
    const int next_threshold = threshold - pick;
    std::uint32_t next_small = 0U;
    if (next_threshold > 1) {
        next_small = (small_mask ^ bit) & low_mask(static_cast<std::uint32_t>(next_threshold));
    }
    return next_small == 0U || !blocked_can_win(table, next_small, next_threshold);
}

[[nodiscard]] auto can_force_win(std::uint32_t available_mask, int remaining, std::uint32_t* table) -> bool;

[[nodiscard]] auto try_move(std::uint32_t* table, std::uint32_t available_mask, int remaining, std::uint32_t bit, int pick) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): internal (table, available_mask, remaining, bit, pick) call contract
    const std::uint32_t next_available = available_mask ^ bit;
    const MemoState child = read_state(table, kBlockedWords, next_available);
    if (child == MemoState::Unknown) {
        if (!can_force_win(next_available, remaining - pick, table)) {
            write_state(table, kBlockedWords, available_mask, MemoState::Win);
            return true;
        }
        return false;
    }
    if (child == MemoState::Lose) {
        write_state(table, kBlockedWords, available_mask, MemoState::Win);
        return true;
    }
    return false;
}

[[nodiscard]] auto can_force_win(std::uint32_t available_mask, int remaining, std::uint32_t* table) -> bool {
    if (available_mask == 0U) {
        return false;
    }

    const int max_pick = std::bit_width(available_mask);
    const std::uint32_t max_bit = std::bit_floor(available_mask);
    const std::uint32_t rest = available_mask ^ max_bit;
    const int threshold = remaining - max_pick;

    // With M1 = max_pick and M2 = bit_width(rest): when M2 >= threshold, picking
    // M1 or any value >= threshold hands the opponent an immediate win, so only
    // values below threshold are playable and the subgame depends solely on
    // (playable subset, threshold).
    if (std::bit_width(rest) >= threshold) {
        const std::uint32_t small = available_mask & low_mask(static_cast<std::uint32_t>(threshold));
        const bool result = small != 0U && blocked_can_win(table, small, threshold);
        write_state(table, kBlockedWords, available_mask, result ? MemoState::Win : MemoState::Lose);
        return result;
    }

    // All moves are safe; trying the largest pick first explores fewer states
    // than pure ascending order, then the remaining moves follow ascending.
    if (try_move(table, available_mask, remaining, max_bit, max_pick)) {
        return true;
    }
    for (std::uint32_t candidates = rest; candidates != 0U;) {
        const std::uint32_t bit = candidates & (~candidates + 1U);
        const int pick = std::countr_zero(candidates) + 1;
        candidates ^= bit;
        if (try_move(table, available_mask, remaining, bit, pick)) {
            return true;
        }
    }

    write_state(table, kBlockedWords, available_mask, MemoState::Lose);
    return false;
}

}  // namespace

class Solution {
public:
    auto canIWin(int max_choosable_integer, int desired_total) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (maxChoosableInteger, desiredTotal) parameter order
        if (desired_total <= 0) {
            return true;
        }

        if (desired_total <= max_choosable_integer) {
            return true;
        }

        const int pool_sum = max_choosable_integer * (max_choosable_integer + 1) / 2;
        if (pool_sum < desired_total) {
            return false;
        }

        if (pool_sum == desired_total) {
            return (max_choosable_integer % 2) != 0;
        }

        if ((max_choosable_integer % 2) == 0 && desired_total % (max_choosable_integer + 1) == 0) {
            return false;
        }

        const std::uint32_t full_mask = (1U << static_cast<unsigned int>(max_choosable_integer)) - 1U;
        const std::size_t state_count = std::size_t{1} << static_cast<unsigned int>(max_choosable_integer);
        memo_.assign(kBlockedWords + ((state_count + kStatesPerWord - 1U) / kStatesPerWord), 0U);
        return can_force_win(full_mask, desired_total, memo_.data());
    }

private:
    std::vector<std::uint32_t> memo_;
};
