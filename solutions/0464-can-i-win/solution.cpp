#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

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
        memo_.assign((state_count + kStatesPerWord - 1U) / kStatesPerWord, 0U);
        return can_force_win(full_mask, desired_total);
    }

private:
    enum class MemoState : std::uint8_t {
        Unknown = 0U,
        Lose = 1U,
        Win = 2U,
    };

    static constexpr std::uint32_t kStateBits = 2U;
    static constexpr std::uint32_t kStatesPerWord = 16U;
    static constexpr std::uint32_t kStateMask = (1U << kStateBits) - 1U;

    [[nodiscard]] auto memo_get(std::uint32_t available_mask) const -> MemoState {
        const std::size_t word_index = available_mask / kStatesPerWord;
        const std::uint32_t shift = (available_mask & (kStatesPerWord - 1U)) * kStateBits;
        const std::uint32_t state = (memo_[word_index] >> shift) & kStateMask;
        return static_cast<MemoState>(state);
    }

    auto memo_set(std::uint32_t available_mask, MemoState state) -> void {
        const std::size_t word_index = available_mask / kStatesPerWord;
        const std::uint32_t shift = (available_mask & (kStatesPerWord - 1U)) * kStateBits;
        const auto state_bits = static_cast<std::uint32_t>(state);
        memo_[word_index] = (memo_[word_index] & ~(kStateMask << shift)) | (state_bits << shift);
    }

    auto can_force_win(std::uint32_t available_mask, int remaining) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): (available_mask, remaining) ordering is fixed by the memoized DFS call contract
        for (std::uint32_t candidates = available_mask; candidates != 0U;) {
            const std::uint32_t bit = candidates & (~candidates + 1U);
            const int pick = std::countr_zero(candidates) + 1;
            candidates ^= bit;

            const std::uint32_t next_available = available_mask ^ bit;
            const MemoState child = memo_get(next_available);
            if (child == MemoState::Lose) {
                memo_set(available_mask, MemoState::Win);
                return true;
            }

            if (child != MemoState::Unknown) {
                continue;
            }

            const int next_remaining = remaining - pick;
            if (std::bit_width(next_available) >= next_remaining) {
                continue;
            }

            if (!can_force_win(next_available, next_remaining)) {
                memo_set(available_mask, MemoState::Win);
                return true;
            }
        }

        memo_set(available_mask, MemoState::Lose);
        return false;
    }

    std::vector<std::uint32_t> memo_;
};
