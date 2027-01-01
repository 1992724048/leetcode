#include <algorithm>
#include <cstddef>
#include <queue>
#include <string>
#include <vector>

class Solution {
public:
    auto movesToStamp(std::string stamp, std::string target) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        const std::size_t stamp_length = stamp.size();
        const std::size_t target_length = target.size();
        const std::size_t window_count = target_length - stamp_length + 1;
        std::vector<std::size_t> matched(window_count, 0);

        for (std::size_t start = 0; start < window_count; ++start) {
            for (std::size_t offset = 0; offset < stamp_length; ++offset) {
                if (target[start + offset] == stamp[offset]) {
                    ++matched[start];
                }
            }
        }

        std::vector<char> queued(window_count, 0);
        std::vector<char> processed(window_count, 0);
        std::queue<std::size_t> pending;
        for (std::size_t start = 0; start < window_count; ++start) {
            if (matched[start] == stamp_length) {
                queued[start] = 1;
                pending.push(start);
            }
        }

        std::vector<int> order;
        std::size_t covered = 0;
        while (!pending.empty()) {
            const std::size_t start = pending.front();
            pending.pop();
            if (processed[start] != 0) {
                continue;
            }

            processed[start] = 1;
            order.push_back(static_cast<int>(start));
            cover_window(start, stamp, target, matched, queued, pending, covered);
        }

        if (covered != target_length) {
            return {};
        }

        std::ranges::reverse(order);
        return order;
    }

private:
    static auto cover_window(const std::size_t start, const std::string& stamp, std::string& target, std::vector<std::size_t>& matched, std::vector<char>& queued, std::queue<std::size_t>& pending, std::size_t& covered) -> void {
        const std::size_t stamp_length = stamp.size();
        const std::size_t window_count = matched.size();

        for (std::size_t offset = 0; offset < stamp_length; ++offset) {
            const std::size_t index = start + offset;
            if (target[index] == '?') {
                continue;
            }

            const char original = target[index];
            target[index] = '?';
            ++covered;
            const std::size_t first_start = index + 1 >= stamp_length ? index + 1 - stamp_length : 0;
            const std::size_t last_start = std::min(index, window_count - 1);
            for (std::size_t other = first_start; other <= last_start; ++other) {
                if (original != stamp[index - other]) {
                    ++matched[other];
                }
                if (matched[other] == stamp_length && queued[other] == 0) {
                    queued[other] = 1;
                    pending.push(other);
                }
            }
        }
    }
};
