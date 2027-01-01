#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;
constexpr int unreachable_distance = 1000;

using LetterCounts = std::array<int, alphabet_size>;

auto build_letter_counts(const std::string& word) -> LetterCounts {
    LetterCounts counts{};
    for (const char letter : word) {
        ++counts.at(static_cast<std::size_t>(letter - 'a'));
    }

    return counts;
}

}  // namespace

class Solution {
public:
    auto minStickers(std::vector<std::string>& stickers, std::string target) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        const std::size_t target_length = target.size();
        const std::size_t state_count = std::size_t{1} << target_length;

        std::vector<LetterCounts> sticker_counts;
        sticker_counts.reserve(stickers.size());
        for (const std::string& sticker : stickers) {
            sticker_counts.push_back(build_letter_counts(sticker));
        }

        std::vector<int> min_stickers(state_count, unreachable_distance);
        min_stickers[0] = 0;
        for (std::size_t mask = 0; mask + 1 < state_count; ++mask) {
            if (min_stickers[mask] == unreachable_distance) {
                continue;
            }

            std::size_t first_uncovered = 0;
            while ((mask & (std::size_t{1} << first_uncovered)) != 0) {
                ++first_uncovered;
            }
            const auto needed_index = static_cast<std::size_t>(target[first_uncovered] - 'a');

            for (const LetterCounts& counts : sticker_counts) {
                if (counts.at(needed_index) == 0) {
                    continue;
                }

                LetterCounts remaining = counts;
                std::size_t next_mask = mask;
                for (std::size_t position = first_uncovered; position < target_length; ++position) {
                    if ((next_mask & (std::size_t{1} << position)) != 0) {
                        continue;
                    }

                    const auto letter_index = static_cast<std::size_t>(target[position] - 'a');
                    if (remaining.at(letter_index) > 0) {
                        --remaining.at(letter_index);
                        next_mask |= std::size_t{1} << position;
                    }
                }

                min_stickers[next_mask] = std::min(min_stickers[next_mask], min_stickers[mask] + 1);
            }
        }

        const int answer = min_stickers[state_count - 1];
        return answer == unreachable_distance ? -1 : answer;
    }
};
