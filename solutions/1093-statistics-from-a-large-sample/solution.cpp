#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto sampleStats(std::vector<int>& count) -> std::vector<double> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::int64_t total = 0;
        std::int64_t weighted_sum = 0;
        double minimum = 0.0;
        double maximum = 0.0;
        int mode = 0;
        std::int64_t mode_count = 0;
        for (std::size_t value = 0; value < count.size(); ++value) {
            const auto occurrences = static_cast<std::int64_t>(count[value]);
            if (occurrences == 0) {
                continue;
            }
            const auto value_as_double = static_cast<double>(value);
            if (total == 0) {
                minimum = value_as_double;
            }
            maximum = value_as_double;
            total += occurrences;
            weighted_sum += occurrences * static_cast<std::int64_t>(value);
            if (occurrences > mode_count) {
                mode_count = occurrences;
                mode = static_cast<int>(value);
            }
        }

        const auto value_at = [&count](std::int64_t rank) -> double {
            std::int64_t seen = 0;
            for (std::size_t value = 0; value < count.size(); ++value) {
                seen += count[value];
                if (seen >= rank) {
                    return static_cast<double>(value);
                }
            }
            return 0.0;
        };

        constexpr double median_divisor = 2.0;
        double median = 0.0;
        if (total % 2 == 1) {
            median = value_at((total + 1) / 2);
        } else {
            median = (value_at(total / 2) + value_at((total / 2) + 1)) / median_divisor;
        }

        const double mean = static_cast<double>(weighted_sum) / static_cast<double>(total);
        return {minimum, maximum, mean, median, static_cast<double>(mode)};
    }
};
