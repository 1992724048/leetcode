#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace {

constexpr std::size_t sequence_length = 10;
constexpr unsigned int bits_per_symbol = 2;
constexpr unsigned int window_mask = (1U << (sequence_length * bits_per_symbol)) - 1U;
constexpr std::size_t window_count = std::size_t{1} << (sequence_length * bits_per_symbol);
constexpr std::size_t state_array_size = window_count / 4;
constexpr unsigned int seen_once_mask = 0x1U;
constexpr unsigned int reported_mask = 0x2U;

// 'A'/'C'/'G'/'T' 的 ASCII 码经 (symbol >> 1) & 3 得到 0/1/3/2，两两互异，足以唯一标识窗口
constexpr auto nucleotide_code(const char symbol) -> unsigned int {
    return (static_cast<unsigned int>(static_cast<unsigned char>(symbol)) >> 1U) & 3U;
}

}  // namespace

class Solution {
public:
    auto findRepeatedDnaSequences(std::string sequence) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        std::vector<std::string> repeated;
        if (sequence.size() < sequence_length) {
            return repeated;
        }

        std::vector<std::uint8_t> window_states(state_array_size, 0);
        unsigned int window = 0;
        for (std::size_t index = 0; index + 1 < sequence_length; ++index) {
            window = (window << bits_per_symbol) | nucleotide_code(sequence[index]);
        }

        for (std::size_t index = sequence_length - 1; index < sequence.size(); ++index) {
            window = ((window << bits_per_symbol) | nucleotide_code(sequence[index])) & window_mask;

            const std::size_t state_index = window >> 2U;
            const unsigned int shift = (window & 3U) * 2U;
            const unsigned int state = (static_cast<unsigned int>(window_states[state_index]) >> shift) & 3U;
            if ((state & seen_once_mask) == 0U) {
                window_states[state_index] |= static_cast<std::uint8_t>(seen_once_mask << shift);
            } else if ((state & reported_mask) == 0U) {
                window_states[state_index] |= static_cast<std::uint8_t>(reported_mask << shift);
                repeated.push_back(sequence.substr(index + 1 - sequence_length, sequence_length));
            }
        }

        return repeated;
    }
};
