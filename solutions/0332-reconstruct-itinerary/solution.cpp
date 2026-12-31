#include <algorithm>
#include <functional>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto findItinerary(std::vector<std::vector<std::string>>& tickets) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        using DepartureQueue = std::priority_queue<std::string, std::vector<std::string>, std::greater<>>;

        std::unordered_map<std::string, DepartureQueue> graph;
        for (const auto& ticket : tickets) {
            graph[ticket[0]].push(ticket[1]);
        }

        std::vector<std::string> route;
        route.reserve(tickets.size() + 1);

        auto visit = [&](auto& self, const std::string& airport) -> void {
            auto& departures = graph[airport];
            while (!departures.empty()) {
                const std::string next_airport = departures.top();
                departures.pop();
                self(self, next_airport);
            }

            route.push_back(airport);
        };
        visit(visit, "JFK");

        std::ranges::reverse(route);
        return route;
    }
};
