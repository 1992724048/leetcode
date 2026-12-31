#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr std::size_t wheel_modulus = 30;
constexpr std::size_t wheel_slots = 8;
constexpr std::array<std::size_t, wheel_slots> wheel_residues = {1, 7, 11, 13, 17, 19, 23, 29};
constexpr std::array<std::size_t, wheel_slots> wheel_gaps = {6, 4, 2, 4, 2, 4, 6, 2};
constexpr std::array<int, 3> small_primes = {2, 3, 5};
constexpr std::size_t padding_slack = 64;

auto residue_slot(std::size_t residue) -> std::size_t {
    for (std::size_t slot = 0; slot < wheel_slots; ++slot) {
        if (wheel_residues.at(slot) == residue) {
            return slot;
        }
    }
    return wheel_slots;
}

auto compressed_index(std::size_t value) -> std::size_t {
    return ((value / wheel_modulus) * wheel_slots) + residue_slot(value % wheel_modulus);
}

auto wheel_steps(std::size_t prime) -> std::array<std::size_t, wheel_slots> {
    std::array<std::size_t, wheel_slots> steps{};
    const std::size_t prime_slot = residue_slot(prime % wheel_modulus);
    for (std::size_t phase = 0; phase < wheel_slots; ++phase) {
        const std::size_t slot = (prime_slot + phase) % wheel_slots;
        const std::size_t lower = prime * wheel_residues.at(slot);
        const std::size_t upper = lower + (prime * wheel_gaps.at(slot));
        steps.at(phase) = compressed_index(upper) - compressed_index(lower);
    }
    return steps;
}

}  // namespace

class Solution {
public:
    auto countPrimes(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (n <= 2) {
            return 0;
        }

        const auto limit = static_cast<std::size_t>(n);
        std::size_t compressed_size = (limit / wheel_modulus) * wheel_slots;
        const std::size_t remainder = limit % wheel_modulus;
        for (const std::size_t residue : wheel_residues) {
            if (residue < remainder) {
                ++compressed_size;
            }
        }

        const auto padding = (wheel_slots * static_cast<std::size_t>(std::sqrt(static_cast<double>(limit)))) + padding_slack;
        std::vector<std::uint8_t> composite(compressed_size + padding, 0);

        for (std::size_t index = 1; index < compressed_size; ++index) {
            if (composite[index] != 0) {
                continue;
            }

            const std::size_t block = index / wheel_slots;
            const std::size_t prime = (block * wheel_modulus) + wheel_residues.at(index % wheel_slots);
            const std::size_t prime_sq = prime * prime;
            if (prime_sq >= limit) {
                break;
            }

            const auto [step0, step1, step2, step3, step4, step5, step6, step7] = wheel_steps(prime);
            std::size_t multiple = compressed_index(prime_sq);
            while (multiple < compressed_size) {
                composite[multiple] = 1;
                multiple += step0;
                composite[multiple] = 1;
                multiple += step1;
                composite[multiple] = 1;
                multiple += step2;
                composite[multiple] = 1;
                multiple += step3;
                composite[multiple] = 1;
                multiple += step4;
                composite[multiple] = 1;
                multiple += step5;
                composite[multiple] = 1;
                multiple += step6;
                composite[multiple] = 1;
                multiple += step7;
            }
        }

        int prime_count = 0;
        for (const int small_prime : small_primes) {
            if (small_prime < n) {
                ++prime_count;
            }
        }

        if (compressed_size > 1) {
            const auto begin = composite.begin() + 1;
            const auto end = composite.begin() + static_cast<std::ptrdiff_t>(compressed_size);
            prime_count += static_cast<int>(std::count(begin, end, std::uint8_t{0}));
        }

        return prime_count;
    }
};
