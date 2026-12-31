#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto getMaxRepetitions(std::string first, int first_count, std::string second, int second_count) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member function with by-value string parameters
        const std::size_t length = second.size();
        std::vector<int> seen_step(length, -1);
        std::vector<int> seen_completed(length, 0);

        std::size_t position = 0;
        int completed = 0;
        int step = 0;
        bool jumped = false;

        while (step < first_count) {
            for (const char current : first) {
                if (current != second[position]) {
                    continue;
                }

                ++position;
                if (position == length) {
                    position = 0;
                    ++completed;
                }
            }
            ++step;

            if (jumped || seen_step[position] == -1) {
                if (!jumped) {
                    seen_step[position] = step;
                    seen_completed[position] = completed;
                }
                continue;
            }

            const int cycle_length = step - seen_step[position];
            const int cycle_completed = completed - seen_completed[position];
            const int remaining = first_count - step;
            const int cycles = remaining / cycle_length;
            step += cycles * cycle_length;
            completed += cycles * cycle_completed;
            jumped = true;
        }

        return completed / second_count;
    }
};
