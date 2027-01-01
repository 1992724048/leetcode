#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto numFriendRequests(std::vector<int>& ages) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int max_age = 120;
        constexpr int min_request_age = 100;
        constexpr int twice_margin = 14;

        std::vector<int> counts(static_cast<std::size_t>(max_age) + 1, 0);
        for (const int age : ages) {
            ++counts[static_cast<std::size_t>(age)];
        }

        std::int64_t total = 0;
        for (int sender = 1; sender <= max_age; ++sender) {
            const int sender_count = counts[static_cast<std::size_t>(sender)];
            if (sender_count == 0) {
                continue;
            }
            for (int receiver = 1; receiver <= max_age; ++receiver) {
                const int receiver_count = counts[static_cast<std::size_t>(receiver)];
                if (receiver_count == 0) {
                    continue;
                }
                if (2 * receiver <= sender + twice_margin) {
                    continue;
                }
                if (receiver > sender) {
                    continue;
                }
                if (receiver > min_request_age && sender < min_request_age) {
                    continue;
                }

                int requests = sender_count * receiver_count;
                if (sender == receiver) {
                    requests -= sender_count;
                }
                total += requests;
            }
        }

        return static_cast<int>(total);
    }
};
