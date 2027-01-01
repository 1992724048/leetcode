#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

class Solution {
public:
    auto uniqueLetterString(std::string s) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter and parameter name s
        constexpr std::size_t alphabet_size = 26;
        std::array<int, alphabet_size> previous_previous{};
        std::array<int, alphabet_size> previous{};
        previous_previous.fill(-1);
        previous.fill(-1);

        const int length = static_cast<int>(s.size());
        std::int64_t total = 0;
        for (int index = 0; index < length; ++index) {
            const auto letter = static_cast<std::size_t>(s[static_cast<std::size_t>(index)] - 'A');
            const int current_previous = previous.at(letter);
            const int current_previous_previous = previous_previous.at(letter);
            total += static_cast<std::int64_t>(current_previous - current_previous_previous) * (index - current_previous);
            previous_previous.at(letter) = current_previous;
            previous.at(letter) = index;
        }

        for (std::size_t letter = 0; letter < alphabet_size; ++letter) {
            const int last = previous.at(letter);
            const int before_last = previous_previous.at(letter);
            total += static_cast<std::int64_t>(last - before_last) * (length - last);
        }

        return static_cast<int>(total);
    }
};
