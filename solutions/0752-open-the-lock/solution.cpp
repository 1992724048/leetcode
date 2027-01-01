#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

constexpr int state_count = 10000;
constexpr int decimal_base = 10;
constexpr std::size_t neighbor_count = 8;
constexpr std::array<int, 4> wheel_places{1000, 100, 10, 1};

auto encode_code(std::string_view code) -> int {
    int value = 0;
    for (const char digit : code) {
        value = (value * decimal_base) + (digit - '0');
    }

    return value;
}

}  // namespace

class Solution {
public:
    auto openLock(std::vector<std::string>& deadends, std::string target) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::array<bool, state_count> blocked{};
        for (const std::string& deadend : deadends) {
            blocked.at(static_cast<std::size_t>(encode_code(deadend))) = true;
        }

        const int goal = encode_code(target);
        if (blocked.at(0)) {
            return -1;
        }
        if (goal == 0) {
            return 0;
        }

        std::array<bool, state_count> visited{};
        visited.at(0) = true;
        std::vector<int> frontier{0};
        int turns = 0;

        while (!frontier.empty()) {
            ++turns;
            std::vector<int> next_frontier;
            next_frontier.reserve(frontier.size() * neighbor_count);
            for (const int state : frontier) {
                for (const int place : wheel_places) {
                    const int digit = (state / place) % decimal_base;
                    const int up_step = (((digit + 1) % decimal_base) - digit) * place;
                    const int down_step = (((digit + decimal_base - 1) % decimal_base) - digit) * place;
                    for (const int candidate : {state + up_step, state + down_step}) {
                        const auto candidate_index = static_cast<std::size_t>(candidate);
                        if (blocked.at(candidate_index) || visited.at(candidate_index)) {
                            continue;
                        }
                        if (candidate == goal) {
                            return turns;
                        }

                        visited.at(candidate_index) = true;
                        next_frontier.push_back(candidate);
                    }
                }
            }
            frontier = std::move(next_frontier);
        }

        return -1;
    }
};
