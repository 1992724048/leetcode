#include <cstddef>
#include <string>
#include <utility>

class Solution {
public:
    auto countAndSay(int n) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::string current = "1";

        for (int step = 1; step < n; ++step) {
            std::string next;
            next.reserve(current.size() * 2);

            std::size_t run_start = 0;
            while (run_start < current.size()) {
                std::size_t run_end = run_start + 1;
                while (run_end < current.size() && current[run_end] == current[run_start]) {
                    ++run_end;
                }

                next.push_back(static_cast<char>('0' + static_cast<int>(run_end - run_start)));
                next.push_back(current[run_start]);
                run_start = run_end;
            }

            current = std::move(next);
        }

        return current;
    }
};
