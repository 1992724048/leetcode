#include <cstddef>
#include <queue>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto numBusesToDestination(std::vector<std::vector<int>>& routes, int source, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        if (source == target) {
            return 0;
        }

        const auto station_routes = build_station_routes(routes);
        if (!station_routes.contains(source) || !station_routes.contains(target)) {
            return -1;
        }

        std::vector<char> visited(routes.size(), 0);
        std::queue<std::size_t> pending;
        for (const std::size_t route : station_routes.at(source)) {
            visited[route] = 1;
            pending.push(route);
        }

        int bus_count = 1;
        while (!pending.empty()) {
            const std::size_t layer_size = pending.size();
            for (std::size_t step = 0; step < layer_size; ++step) {
                const std::size_t route = pending.front();
                pending.pop();
                for (const int station : routes[route]) {
                    if (station == target) {
                        return bus_count;
                    }
                    enqueue_unvisited(station_routes.at(station), visited, pending);
                }
            }
            ++bus_count;
        }

        return -1;
    }

private:
    static auto build_station_routes(const std::vector<std::vector<int>>& routes) -> std::unordered_map<int, std::vector<std::size_t>> {
        std::size_t total_stops = 0;
        for (const std::vector<int>& route : routes) {
            total_stops += route.size();
        }

        std::unordered_map<int, std::vector<std::size_t>> station_routes;
        station_routes.reserve(total_stops);
        for (std::size_t route = 0; route < routes.size(); ++route) {
            for (const int station : routes[route]) {
                station_routes[station].push_back(route);
            }
        }

        return station_routes;
    }

    static auto enqueue_unvisited(const std::vector<std::size_t>& adjacent_routes, std::vector<char>& visited, std::queue<std::size_t>& pending) -> void {
        for (const std::size_t next_route : adjacent_routes) {
            if (visited[next_route] == 0) {
                visited[next_route] = 1;
                pending.push(next_route);
            }
        }
    }
};
