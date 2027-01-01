#include <algorithm>
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>

class Solution {
public:
    auto findCheapestPrice(int n, std::vector<std::vector<int>>& flights, int src, int dst, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the non-static member signature, parameter order and short parameter names
        const int infinity = std::numeric_limits<int>::max() / 2;
        std::vector<int> best(static_cast<std::size_t>(n), infinity);
        best[static_cast<std::size_t>(src)] = 0;

        for (int step = 0; step <= k; ++step) {
            std::vector<int> next_best = best;
            for (const auto& flight : flights) {
                const int from_city = flight[0];
                const int to_city = flight[1];
                const int price = flight[2];
                const int from_cost = best[static_cast<std::size_t>(from_city)];
                if (from_cost == infinity) {
                    continue;
                }

                const auto to_index = static_cast<std::size_t>(to_city);
                next_best[to_index] = std::min(next_best[to_index], from_cost + price);
            }

            best = std::move(next_best);
        }

        const int answer = best[static_cast<std::size_t>(dst)];
        return answer == infinity ? -1 : answer;
    }
};
