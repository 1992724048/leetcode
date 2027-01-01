#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr int kWordLength = 6;

auto count_matches(const std::string& left, const std::string& right) -> int {
    int matches = 0;
    for (int index = 0; index < kWordLength; ++index) {
        if (left[static_cast<std::size_t>(index)] == right[static_cast<std::size_t>(index)]) {
            ++matches;
        }
    }

    return matches;
}

auto choose_best_candidate(const std::vector<std::string>& candidates) -> std::size_t {
    std::size_t best = 0;
    int best_worst_case = std::numeric_limits<int>::max();

    for (std::size_t first = 0; first < candidates.size(); ++first) {
        std::array<int, kWordLength + 1> buckets{};
        for (const std::string& candidate : candidates) {
            const int matches = count_matches(candidates[first], candidate);
            ++buckets.at(static_cast<std::size_t>(matches));
        }

        int worst_case = 0;
        for (int matches = 0; matches < kWordLength; ++matches) {
            worst_case = std::max(worst_case, buckets.at(static_cast<std::size_t>(matches)));
        }

        if (worst_case < best_worst_case) {
            best_worst_case = worst_case;
            best = first;
        }
    }

    return best;
}

}  // namespace

class Solution {
public:
    auto findSecretWord(std::vector<std::string>& words, Master& master) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::string> candidates = words;

        while (!candidates.empty()) {
            const std::string guess = candidates[choose_best_candidate(candidates)];
            const int matches = master.guess(guess);
            if (matches == kWordLength) {
                return;
            }

            std::vector<std::string> remaining;
            remaining.reserve(candidates.size());
            for (const std::string& candidate : candidates) {
                if (count_matches(candidate, guess) == matches) {
                    remaining.push_back(candidate);
                }
            }
            candidates = std::move(remaining);
        }
    }
};
