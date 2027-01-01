#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

constexpr std::size_t color_count = 6;

using TopChoices = std::array<std::array<std::uint8_t, color_count>, color_count>;

auto can_complete(const std::string& row, const TopChoices& tops, std::unordered_set<std::string>& failed) -> bool;

auto extend_row(const std::string& row, std::string& next_row, const std::size_t position, const TopChoices& tops, std::unordered_set<std::string>& failed) -> bool {
    if (position == next_row.size()) {
        return can_complete(next_row, tops, failed);
    }

    const auto left = static_cast<std::size_t>(row[position] - 'A');
    const auto right = static_cast<std::size_t>(row[position + 1] - 'A');
    auto pending = static_cast<unsigned int>(tops[left][right]);  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index): left/right 由字符域 'A'..'F' 映射，恒在 0..5
    while (pending != 0U) {
        const int letter = std::countr_zero(pending);
        next_row[position] = static_cast<char>('A' + letter);
        if (extend_row(row, next_row, position + 1, tops, failed)) {
            return true;
        }
        pending &= pending - 1U;
    }

    return false;
}

auto can_complete(const std::string& row, const TopChoices& tops, std::unordered_set<std::string>& failed) -> bool {
    if (row.size() == 1) {
        return true;
    }
    if (failed.contains(row)) {
        return false;
    }

    std::string next_row(row.size() - 1, 'A');
    if (extend_row(row, next_row, 0, tops, failed)) {
        return true;
    }
    failed.insert(row);
    return false;
}

}  // namespace

class Solution {
public:
    auto pyramidTransition(std::string bottom, std::vector<std::string>& allowed) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        TopChoices tops{};
        for (const std::string& pattern : allowed) {
            const auto left = static_cast<std::size_t>(pattern[0] - 'A');
            const auto right = static_cast<std::size_t>(pattern[1] - 'A');
            const auto top_bit = static_cast<std::uint8_t>(1U << static_cast<unsigned int>(pattern[2] - 'A'));
            tops[left][right] = static_cast<std::uint8_t>(tops[left][right] | top_bit);  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index): left/right 由字符域 'A'..'F' 映射，恒在 0..5
        }

        std::unordered_set<std::string> failed;
        return can_complete(bottom, tops, failed);
    }
};
