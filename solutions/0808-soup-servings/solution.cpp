#include <cstddef>
#include <vector>

class Solution {
public:
    auto soupServings(int n) -> double {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        constexpr int exact_answer_threshold = 10000;
        constexpr int serving_unit = 25;
        constexpr double tie_probability = 0.5;
        constexpr double operation_count = 4.0;
        if (n >= exact_answer_threshold) {
            return 1.0;
        }

        const int scaled = (n + serving_unit - 1) / serving_unit;
        const std::size_t dimension = static_cast<std::size_t>(scaled) + 1;
        std::vector<std::vector<double>> probability(dimension, std::vector<double>(dimension, 0.0));
        probability[0][0] = tie_probability;
        for (std::size_t remaining_b = 1; remaining_b < dimension; ++remaining_b) {
            probability[0][remaining_b] = 1.0;
        }

        const auto clamped = [](const int amount) -> std::size_t {
            return static_cast<std::size_t>(amount > 0 ? amount : 0);
        };

        for (std::size_t remaining_a = 1; remaining_a < dimension; ++remaining_a) {
            for (std::size_t remaining_b = 1; remaining_b < dimension; ++remaining_b) {
                const int amount_a = static_cast<int>(remaining_a);
                const int amount_b = static_cast<int>(remaining_b);
                const double total = probability[clamped(amount_a - 4)][remaining_b]
                    + probability[clamped(amount_a - 3)][clamped(amount_b - 1)]
                    + probability[clamped(amount_a - 2)][clamped(amount_b - 2)]
                    + probability[clamped(amount_a - 1)][clamped(amount_b - 3)];
                probability[remaining_a][remaining_b] = total / operation_count;
            }
        }

        return probability[static_cast<std::size_t>(scaled)][static_cast<std::size_t>(scaled)];
    }
};
