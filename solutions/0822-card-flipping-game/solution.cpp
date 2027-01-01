#include <bitset>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto flipgame(std::vector<int>& fronts, std::vector<int>& backs) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        constexpr std::size_t max_value = 2000;
        std::bitset<max_value + 1> forbidden;
        std::bitset<max_value + 1> present;

        for (std::size_t index = 0; index < fronts.size(); ++index) {
            const int front = fronts[index];
            const int back = backs[index];
            const auto front_index = static_cast<std::size_t>(front);
            const auto back_index = static_cast<std::size_t>(back);
            present.set(front_index);
            present.set(back_index);
            if (front == back) {
                forbidden.set(front_index);
            }
        }

        for (std::size_t value = 1; value <= max_value; ++value) {
            if (present.test(value) && !forbidden.test(value)) {
                return static_cast<int>(value);
            }
        }

        return 0;
    }
};
