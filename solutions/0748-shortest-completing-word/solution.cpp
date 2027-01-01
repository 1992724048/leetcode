#include <array>
#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;

auto letter_counts(std::string_view text) -> std::array<int, alphabet_size> {
    std::array<int, alphabet_size> counts{};
    for (const char symbol : text) {
        const auto unsigned_symbol = static_cast<unsigned char>(symbol);
        if (std::isalpha(unsigned_symbol) == 0) {
            continue;
        }

        const char lower = static_cast<char>(std::tolower(unsigned_symbol));
        counts.at(static_cast<std::size_t>(lower - 'a')) += 1;
    }

    return counts;
}

auto covers_all(const std::array<int, alphabet_size>& available, const std::array<int, alphabet_size>& required) -> bool {
    for (std::size_t letter = 0; letter < alphabet_size; ++letter) {
        if (available.at(letter) < required.at(letter)) {
            return false;
        }
    }

    return true;
}

}  // namespace

class Solution {
public:
    auto shortestCompletingWord(std::string licensePlate, std::vector<std::string>& words) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        const auto required = letter_counts(licensePlate);
        std::size_t best_index = words.size();
        for (std::size_t index = 0; index < words.size(); ++index) {
            if (best_index != words.size() && words[index].size() >= words[best_index].size()) {
                continue;
            }

            if (covers_all(letter_counts(words[index]), required)) {
                best_index = index;
            }
        }

        if (best_index == words.size()) {
            return {};
        }

        return words[best_index];
    }
};
