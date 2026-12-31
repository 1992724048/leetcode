#include <cstddef>
#include <string>

class Solution {
public:
    auto magicalString(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int seed_length = 3;

        if (n <= 0) {
            return 0;
        }
        if (n <= seed_length) {
            return 1;
        }

        const auto target = static_cast<std::size_t>(n);
        std::string magic = "122";
        magic.reserve(target);

        int ones = 1;
        std::size_t group = 2;
        char next_char = '1';
        while (magic.size() < target) {
            const int repeats = magic[group] - '0';
            for (int step = 0; step < repeats && magic.size() < target; ++step) {
                magic.push_back(next_char);
                if (next_char == '1') {
                    ++ones;
                }
            }

            next_char = (next_char == '1') ? '2' : '1';
            ++group;
        }

        return ones;
    }
};
