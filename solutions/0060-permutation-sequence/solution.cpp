#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto getPermutation(int digit_count, int sequence_rank) -> std::string {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        const auto count = static_cast<std::size_t>(digit_count);

        std::vector<int> factorials(count + 1, 1);
        for (std::size_t value = 2; value <= count; ++value) {
            factorials.at(value) = factorials.at(value - 1) * static_cast<int>(value);
        }

        std::string candidates;
        candidates.reserve(count);
        for (int digit = 1; digit <= digit_count; ++digit) {
            candidates.push_back(static_cast<char>('0' + digit));
        }

        int rank = sequence_rank - 1;
        std::string sequence;
        sequence.reserve(count);

        for (std::size_t remaining = count; remaining > 0; --remaining) {
            const int block_size = factorials.at(remaining - 1);
            const auto block_index = static_cast<std::size_t>(rank / block_size);
            rank %= block_size;

            sequence.push_back(candidates.at(block_index));
            candidates.erase(candidates.begin() + static_cast<std::ptrdiff_t>(block_index));
        }

        return sequence;
    }
};
