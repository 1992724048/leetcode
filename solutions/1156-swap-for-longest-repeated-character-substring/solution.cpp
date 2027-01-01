#include <algorithm>
#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto maxRepOpt1(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::size_t kAlphabetSize = 26;
        const std::size_t length = text.size();
        std::array<int, kAlphabetSize> totals{};
        for (const char letter : text) {
            ++totals.at(static_cast<std::size_t>(letter - 'a'));
        }

        int best = 0;
        std::size_t start = 0;
        while (start < length) {
            std::size_t run_end = start;
            while (run_end < length && text[run_end] == text[start]) {
                ++run_end;
            }
            const int run_length = static_cast<int>(run_end - start);
            const int total_count = totals.at(static_cast<std::size_t>(text[start] - 'a'));
            int candidate = std::min(run_length + 1, total_count);

            // A single foreign character followed by another run of the same letter can be bridged.
            if (run_end + 1 < length && text[run_end + 1] == text[start]) {
                std::size_t next_end = run_end + 1;
                while (next_end < length && text[next_end] == text[start]) {
                    ++next_end;
                }
                const int next_length = static_cast<int>(next_end - run_end - 1);
                candidate = std::min(run_length + next_length + 1, total_count);
            }

            best = std::max(best, candidate);
            start = run_end;
        }

        return best;
    }
};
