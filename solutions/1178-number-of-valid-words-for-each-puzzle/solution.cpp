#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto findNumOfValidWords(std::vector<std::string>& words, std::vector<std::string>& puzzles) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        constexpr char first_letter = 'a';
        constexpr int max_word_letters = 7;

        std::unordered_map<std::uint32_t, int> mask_counts;
        for (const std::string& word : words) {
            std::uint32_t mask = 0;
            for (const char letter : word) {
                mask |= 1U << static_cast<unsigned>(letter - first_letter);
            }
            if (std::popcount(mask) <= max_word_letters) {
                ++mask_counts[mask];
            }
        }

        std::vector<int> answers;
        answers.reserve(puzzles.size());
        for (const std::string& puzzle : puzzles) {
            const std::uint32_t first_bit = 1U << static_cast<unsigned>(puzzle[0] - first_letter);
            std::uint32_t other_bits = 0;
            for (std::size_t index = 1; index < puzzle.size(); ++index) {
                other_bits |= 1U << static_cast<unsigned>(puzzle[index] - first_letter);
            }

            int total = 0;
            std::uint32_t subset = other_bits;
            while (true) {
                const auto found = mask_counts.find(subset | first_bit);
                if (found != mask_counts.end()) {
                    total += found->second;
                }
                if (subset == 0) {
                    break;
                }
                subset = (subset - 1) & other_bits;
            }
            answers.push_back(total);
        }

        return answers;
    }
};
