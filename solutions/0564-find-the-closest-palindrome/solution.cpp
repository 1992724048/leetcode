#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

namespace {

constexpr std::int64_t decimal_base = 10;

auto mirror_prefix(const std::string& prefix_digits, std::size_t total_length) -> std::int64_t {
    std::string palindrome = prefix_digits;
    const std::size_t mirrored_count = total_length / 2;

    for (std::size_t offset = 0; offset < mirrored_count; ++offset) {
        palindrome.push_back(prefix_digits.at(mirrored_count - 1 - offset));
    }

    return std::stoll(palindrome);
}

auto power_of_ten(std::size_t exponent) -> std::int64_t {
    std::int64_t result = 1;
    for (std::size_t step = 0; step < exponent; ++step) {
        result *= decimal_base;
    }

    return result;
}

}  // namespace

class Solution {
public:
    auto nearestPalindromic(std::string n) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,performance-unnecessary-value-param): LeetCode template requires a non-static member function, parameter name n and a by-value string parameter
        const std::size_t length = n.size();
        const std::size_t half = (length + 1) / 2;
        const std::int64_t value = std::stoll(n);
        const std::int64_t prefix = std::stoll(n.substr(0, half));

        std::int64_t best = 0;
        std::int64_t best_distance = std::numeric_limits<std::int64_t>::max();
        const auto consider = [&best, &best_distance, value](std::int64_t candidate) -> void {
            if (candidate == value) {
                return;
            }

            const std::int64_t distance = candidate > value ? candidate - value : value - candidate;
            if (distance < best_distance || (distance == best_distance && candidate < best)) {
                best = candidate;
                best_distance = distance;
            }
        };

        for (const std::int64_t delta : std::array<std::int64_t, 3>{-1, 0, 1}) {
            const std::int64_t neighbor = prefix + delta;
            if (neighbor <= 0) {
                continue;
            }

            const std::string digits = std::to_string(neighbor);
            if (digits.size() != half) {
                continue;
            }
            consider(mirror_prefix(digits, length));
        }

        consider(power_of_ten(length - 1) - 1);
        consider(power_of_ten(length) + 1);

        return std::to_string(best);
    }
};
