#include <cstddef>
#include <vector>

class Solution {
public:
    auto canCompleteCircuit(std::vector<int>& gas, std::vector<int>& cost) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these two vector parameters in this order
        const std::size_t count = gas.size();
        long long total_balance = 0;
        long long tank = 0;
        std::size_t start = 0;

        for (std::size_t index = 0; index < count; ++index) {
            const long long balance = static_cast<long long>(gas[index]) - cost[index];
            total_balance += balance;
            tank += balance;

            if (tank < 0) {
                tank = 0;
                start = index + 1;
            }
        }

        return total_balance >= 0 ? static_cast<int>(start) : -1;
    }
};
