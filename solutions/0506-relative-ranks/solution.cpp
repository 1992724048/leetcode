#include <algorithm>
#include <cstddef>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace {

auto rank_label(const std::size_t place) -> std::string {
    if (place == 1) {
        return "Gold Medal";
    }

    if (place == 2) {
        return "Silver Medal";
    }

    if (place == 3) {
        return "Bronze Medal";
    }

    return std::to_string(place);
}

}  // namespace

class Solution {
public:
    auto findRelativeRanks(std::vector<int>& score) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template fixes the signature
        const std::size_t athlete_count = score.size();
        std::vector<std::pair<int, std::size_t>> ranking;
        ranking.reserve(athlete_count);
        for (std::size_t athlete = 0; athlete < athlete_count; ++athlete) {
            ranking.emplace_back(score.at(athlete), athlete);
        }

        std::ranges::sort(ranking, std::greater<>{});

        std::vector<std::string> ranks(athlete_count);
        for (std::size_t place = 0; place < athlete_count; ++place) {
            ranks.at(ranking.at(place).second) = rank_label(place + 1);
        }

        return ranks;
    }
};
