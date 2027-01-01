#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;

}  // namespace

class Solution {
public:
    auto numTilePossibilities(std::string tiles) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature
        std::vector<int> remaining(alphabet_size, 0);
        for (const char letter : tiles) {
            ++remaining[static_cast<std::size_t>(letter - 'A')];
        }

        return count_sequences(remaining);
    }

private:
    static auto count_sequences(std::vector<int>& remaining) -> int {
        int total = 0;
        for (std::size_t index = 0; index < remaining.size(); ++index) {
            if (remaining[index] == 0) {
                continue;
            }

            --remaining[index];
            total += 1 + count_sequences(remaining);
            ++remaining[index];
        }

        return total;
    }
};
