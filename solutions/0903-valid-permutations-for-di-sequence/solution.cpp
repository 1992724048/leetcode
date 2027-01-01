#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class Solution {
public:
    auto numPermsDISequence(std::string s) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template requires a non-static member function with a by-value parameter and a short name
        constexpr std::int64_t kModulus = 1'000'000'007;
        std::vector<std::int64_t> counts{1};

        for (const char symbol : s) {
            const std::size_t next_size = counts.size() + 1;
            std::vector<std::int64_t> prefix(next_size + 1, 0);
            for (std::size_t index = 0; index < counts.size(); ++index) {
                prefix[index + 1] = (prefix[index] + counts[index]) % kModulus;
            }

            const std::int64_t total = prefix[counts.size()];
            std::vector<std::int64_t> next_counts(next_size, 0);
            if (symbol == 'I') {
                for (std::size_t rank = 0; rank < next_size; ++rank) {
                    next_counts[rank] = prefix[rank];
                }
            } else {
                for (std::size_t rank = 0; rank < next_size; ++rank) {
                    next_counts[rank] = (total - prefix[rank] + kModulus) % kModulus;
                }
            }

            counts = std::move(next_counts);
        }

        std::int64_t answer = 0;
        for (const std::int64_t value : counts) {
            answer = (answer + value) % kModulus;
        }

        return static_cast<int>(answer);
    }
};
