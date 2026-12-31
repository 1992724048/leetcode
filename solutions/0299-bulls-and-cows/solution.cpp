#include <algorithm>
#include <array>
#include <cstddef>
#include <string>

namespace {

constexpr std::size_t digit_count = 10;

}  // namespace

class Solution {
public:
    auto getHint(std::string secret, std::string guess) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with by-value string parameters
        std::array<int, digit_count> unmatched_secret{};
        std::array<int, digit_count> unmatched_guess{};
        int bulls = 0;

        for (std::size_t index = 0; index < secret.size(); ++index) {
            const int secret_digit = secret[index] - '0';
            const int guess_digit = guess[index] - '0';
            if (secret_digit == guess_digit) {
                ++bulls;
                continue;
            }

            ++unmatched_secret.at(static_cast<std::size_t>(secret_digit));
            ++unmatched_guess.at(static_cast<std::size_t>(guess_digit));
        }

        int cows = 0;
        for (std::size_t digit = 0; digit < unmatched_secret.size(); ++digit) {
            cows += std::min(unmatched_secret.at(digit), unmatched_guess.at(digit));
        }

        return std::to_string(bulls) + "A" + std::to_string(cows) + "B";
    }
};
