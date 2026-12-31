#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace {

constexpr std::size_t word_bits = 64;

auto has_reachable_state(const std::span<const std::uint64_t> row_words) -> bool {
    return std::ranges::any_of(row_words, [](const std::uint64_t word) -> bool {
        return word != 0;
    });
}

auto build_allowed_jumps(const std::span<const std::uint64_t> row_words, const std::span<std::uint64_t> allowed_jumps) -> std::size_t {
    const std::size_t word_count = row_words.size();
    std::size_t max_allowed_jump = 0;
    for (std::size_t word = 0; word < word_count; ++word) {
        const std::uint64_t current = row_words[word];
        const std::uint64_t lower = word > 0 ? row_words[word - 1] : std::uint64_t{0};
        const std::uint64_t higher = word + 1 < word_count ? row_words[word + 1] : std::uint64_t{0};
        const std::uint64_t allowed = current
            | (current << std::uint64_t{1})
            | (current >> std::uint64_t{1})
            | (lower >> (word_bits - 1))
            | (higher << (word_bits - 1));
        allowed_jumps[word] = allowed;
        if (allowed != 0) {
            const auto highest_bit = static_cast<std::size_t>(std::bit_width(allowed)) - 1;
            max_allowed_jump = (word * word_bits) + highest_bit;
        }
    }
    return max_allowed_jump;
}

}  // namespace

class Solution {
public:
    auto canCross(std::vector<int>& stones) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        const std::size_t stone_count = stones.size();
        if (stone_count < 2) {
            return !stones.empty();
        }
        if (stones[1] != 1) {
            return false;
        }

        const std::size_t word_count = (stone_count + word_bits - 1) / word_bits;

        // Bit k of row i marks that stone i is reachable with last jump k.
        std::vector<std::uint64_t> reachable(stone_count * word_count, 0);
        reachable[0] = std::uint64_t{1};

        std::vector<std::uint64_t> allowed_jumps(word_count, 0);
        const std::span<const std::uint64_t> all_rows(reachable);
        const std::span<std::uint64_t> allowed_span(allowed_jumps);

        for (std::size_t index = 0; index + 1 < stone_count; ++index) {
            const std::span<const std::uint64_t> row_words = all_rows.subspan(index * word_count, word_count);
            if (!has_reachable_state(row_words)) {
                continue;
            }

            const std::size_t max_allowed_jump = build_allowed_jumps(row_words, allowed_span);
            const std::int64_t base_position = stones[index];

            for (std::size_t next = index + 1; next < stone_count; ++next) {
                const std::int64_t gap = static_cast<std::int64_t>(stones[next]) - base_position;
                if (gap <= 0) {
                    continue;
                }
                const auto gap_size = static_cast<std::size_t>(gap);
                if (gap_size > max_allowed_jump) {
                    break;
                }

                const std::size_t gap_word = gap_size / word_bits;
                const std::size_t gap_bit = gap_size % word_bits;
                if (((allowed_jumps[gap_word] >> gap_bit) & std::uint64_t{1}) == 0) {
                    continue;
                }
                if (next + 1 == stone_count) {
                    return true;
                }
                reachable[(next * word_count) + gap_word] |= std::uint64_t{1} << gap_bit;
            }
        }

        return false;
    }
};
