#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

constexpr std::size_t sequence_length = 10;
constexpr unsigned int bits_per_symbol = 2;
constexpr unsigned int window_mask = (1U << (sequence_length * bits_per_symbol)) - 1U;

auto nucleotide_code(const char symbol) -> unsigned int {
    switch (symbol) {
        case 'A':
            return 0;
        case 'C':
            return 1;
        case 'G':
            return 2;
        default:
            return 3;
    }
}

}  // namespace

class Solution {
public:
    auto findRepeatedDnaSequences(std::string sequence) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        std::vector<std::string> repeated;
        if (sequence.size() < sequence_length) {
            return repeated;
        }

        std::unordered_map<unsigned int, int> occurrence_counts;
        unsigned int window = 0;
        for (std::size_t index = 0; index < sequence.size(); ++index) {
            window = ((window << bits_per_symbol) | nucleotide_code(sequence[index])) & window_mask;
            if (index + 1 < sequence_length) {
                continue;
            }

            const int count = ++occurrence_counts[window];
            if (count == 2) {
                repeated.push_back(sequence.substr(index + 1 - sequence_length, sequence_length));
            }
        }

        return repeated;
    }
};
