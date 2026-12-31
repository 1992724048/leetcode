#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

constexpr double unit_ratio = 1.0;
constexpr double unreachable_ratio = -1.0;

using adjacency_map = std::unordered_map<std::string, std::vector<std::pair<std::string, double>>>;

auto find_ratio(const adjacency_map& graph, const std::string& source, const std::string& destination) -> double {
    if (!graph.contains(source) || !graph.contains(destination)) {
        return unreachable_ratio;
    }

    std::unordered_map<std::string, double> ratios;
    ratios[source] = unit_ratio;
    std::vector<std::string> pending{source};

    while (!pending.empty()) {
        const std::string current = pending.back();
        pending.pop_back();
        const double current_ratio = ratios.at(current);
        if (current == destination) {
            return current_ratio;
        }

        for (const auto& [neighbor, weight] : graph.at(current)) {
            if (ratios.contains(neighbor)) {
                continue;
            }
            ratios[neighbor] = current_ratio * weight;
            pending.push_back(neighbor);
        }
    }

    return unreachable_ratio;
}

}  // namespace

class Solution {
public:
    auto calcEquation(std::vector<std::vector<std::string>>& equations, std::vector<double>& values, std::vector<std::vector<std::string>>& queries) -> std::vector<double> {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function with mutable parameters
        adjacency_map graph;
        for (std::size_t index = 0; index < equations.size(); ++index) {
            const auto& equation = equations.at(index);
            const double value = values.at(index);
            graph[equation.at(0)].emplace_back(equation.at(1), value);
            graph[equation.at(1)].emplace_back(equation.at(0), unit_ratio / value);
        }

        std::vector<double> answers;
        answers.reserve(queries.size());
        for (const auto& query : queries) {
            answers.push_back(find_ratio(graph, query.at(0), query.at(1)));
        }

        return answers;
    }
};
