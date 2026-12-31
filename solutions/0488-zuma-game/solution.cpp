#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <unordered_map>

namespace {

constexpr int color_count = 5;
constexpr std::size_t removal_threshold = 3;
constexpr int impossible = 1000000000;
constexpr std::string_view colors = "RYBGW";

[[nodiscard]] auto color_index(char ball) -> int {
    const std::size_t index = colors.find(ball);
    if (index == std::string_view::npos) {
        return -1;
    }

    return static_cast<int>(index);
}

[[nodiscard]] auto reduce_board(const std::string& board) -> std::string {
    std::string current = board;
    bool changed = true;

    while (changed) {
        changed = false;
        std::string next;
        next.reserve(current.size());

        std::size_t group_begin = 0;
        while (group_begin < current.size()) {
            std::size_t group_end = group_begin;
            while (group_end < current.size() && current[group_end] == current[group_begin]) {
                ++group_end;
            }

            if (group_end - group_begin >= removal_threshold) {
                changed = true;
            } else {
                next.append(current, group_begin, group_end - group_begin);
            }
            group_begin = group_end;
        }

        current = next;
    }

    return current;
}

[[nodiscard]] auto make_key(const std::string& board, const std::array<int, color_count>& hand_counts) -> std::string {
    std::string key = board;
    key.push_back('|');
    for (const int amount : hand_counts) {
        key.push_back(static_cast<char>('0' + amount));
    }

    return key;
}

}  // namespace

class Solution {
public:
    auto findMinStep(std::string board, std::string hand) -> int {  // NOLINT(bugprone-easily-swappable-parameters,performance-unnecessary-value-param): LeetCode template fixes the parameter types
        memo_.clear();

        std::array<int, color_count> hand_counts{};
        for (const char ball : hand) {
            const int index = color_index(ball);
            if (index >= 0) {
                ++hand_counts.at(static_cast<std::size_t>(index));
            }
        }

        const std::string clean_board = reduce_board(board);
        const int answer = solve(clean_board, hand_counts);

        return (answer >= impossible) ? -1 : answer;
    }

private:
    [[nodiscard]] auto solve(const std::string& board, std::array<int, color_count>& hand_counts) -> int {
        if (board.empty()) {
            return 0;
        }

        const std::string key = make_key(board, hand_counts);
        const auto cached = memo_.find(key);
        if (cached != memo_.end()) {
            return cached->second;
        }

        // Only two insertion kinds matter: extending an existing same-colored group, or
        // splitting a pair of another color (an isolated ball in an empty gap is never needed).
        int best = impossible;
        const std::size_t length = board.size();
        for (int color = 0; color < color_count; ++color) {
            const auto slot = static_cast<std::size_t>(color);
            if (hand_counts.at(slot) == 0) {
                continue;
            }

            const char ball = colors.at(slot);
            const bool on_board = board.find(ball) != std::string::npos;
            for (std::size_t position = 0; position < length; ++position) {
                const bool group_start = board[position] == ball && (position == 0 || board[position - 1] != ball);
                const bool splits_pair = position > 0 && board[position] == board[position - 1] && board[position] != ball;
                if (!group_start && !(splits_pair && on_board)) {
                    continue;
                }

                std::string extended = board;
                extended.insert(position, 1, ball);
                const std::string next_board = reduce_board(extended);

                --hand_counts.at(slot);
                const int remaining = solve(next_board, hand_counts);
                ++hand_counts.at(slot);

                if (remaining == 0) {
                    memo_[key] = 1;

                    return 1;
                }
                if (remaining < impossible) {
                    best = std::min(best, remaining + 1);
                }
            }
        }

        memo_[key] = best;

        return best;
    }

    std::unordered_map<std::string, int> memo_;
};
