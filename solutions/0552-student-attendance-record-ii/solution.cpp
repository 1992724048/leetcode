#include <array>
#include <cstddef>
#include <cstdint>

namespace {

constexpr std::int64_t modulo = 1000000007;
constexpr int max_absent_count = 1;
constexpr int late_streak_limit = 3;
constexpr std::size_t attendance_states = 6;

using StateTable = std::array<std::int64_t, attendance_states>;

auto state_index(int absent_count, int late_streak) -> std::size_t {  // NOLINT(bugprone-easily-swappable-parameters): the helper is only called with the (absent, late) pair order defined by the DP state
    const auto absent_slot = static_cast<std::size_t>(absent_count);
    const auto late_slot = static_cast<std::size_t>(late_streak);

    return (absent_slot * static_cast<std::size_t>(late_streak_limit)) + late_slot;
}

auto record_count(const StateTable& current) -> std::int64_t {
    std::int64_t total = 0;
    for (const std::int64_t ways : current) {
        total = (total + ways) % modulo;
    }

    return total;
}

auto advance_table(const StateTable& current) -> StateTable {
    StateTable next{};
    for (int absent = 0; absent <= max_absent_count; ++absent) {
        for (int late = 0; late < late_streak_limit; ++late) {
            const std::int64_t ways = current.at(state_index(absent, late));
            if (ways == 0) {
                continue;
            }

            const std::size_t present_slot = state_index(absent, 0);
            next.at(present_slot) = (next.at(present_slot) + ways) % modulo;

            if (late + 1 < late_streak_limit) {
                const std::size_t late_slot = state_index(absent, late + 1);
                next.at(late_slot) = (next.at(late_slot) + ways) % modulo;
            }

            if (absent == 0) {
                const std::size_t absent_slot = state_index(max_absent_count, 0);
                next.at(absent_slot) = (next.at(absent_slot) + ways) % modulo;
            }
        }
    }

    return next;
}

}  // namespace

class Solution {
public:
    auto checkRecord(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static signature and the parameter name
        StateTable current{};
        current.at(state_index(0, 0)) = 1;
        for (int day = 0; day < n; ++day) {
            current = advance_table(current);
        }

        return static_cast<int>(record_count(current));
    }
};
