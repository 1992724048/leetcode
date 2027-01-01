#include <set>
#include <vector>

namespace {

auto collect_powers(int base, int limit) -> std::vector<int> {  // NOLINT(bugprone-easily-swappable-parameters): base is the value being raised to powers and limit is the upper bound
    std::vector<int> powers;
    long long current = 1;
    while (current <= limit) {
        powers.push_back(static_cast<int>(current));
        if (base == 1) {
            break;
        }
        current *= base;
    }
    return powers;
}

}  // namespace

class Solution {
public:
    auto powerfulIntegers(int x, int y, int bound) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names/order
        const std::vector<int> powers_x = collect_powers(x, bound);
        const std::vector<int> powers_y = collect_powers(y, bound);
        std::set<int> sums;

        for (const int left : powers_x) {
            for (const int right : powers_y) {
                const long long total = static_cast<long long>(left) + right;
                if (total <= bound) {
                    sums.insert(static_cast<int>(total));
                }
            }
        }

        return {sums.begin(), sums.end()};
    }
};
