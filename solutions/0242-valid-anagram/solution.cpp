#include <algorithm>
#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto isAnagram(std::string s, std::string t) -> bool {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        if (s.size() != t.size()) {
            return false;
        }

        constexpr std::size_t alphabet_size = 26;
        std::array<int, alphabet_size> counts{};

        for (std::size_t index = 0; index < s.size(); ++index) {
            const auto source_index = static_cast<std::size_t>(s[index] - 'a');
            const auto target_index = static_cast<std::size_t>(t[index] - 'a');
            ++counts.at(source_index);
            --counts.at(target_index);
        }

        return std::ranges::none_of(counts, [](const int count) -> bool {
            return count != 0;
        });
    }
};
