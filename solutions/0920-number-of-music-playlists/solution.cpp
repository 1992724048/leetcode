#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr int playlist_modulus = 1'000'000'007;

}  // namespace

class Solution {
public:
    auto numMusicPlaylists(int n, int goal, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names/order
        const auto song_count = static_cast<std::size_t>(n);
        const auto playlist_length = static_cast<std::size_t>(goal);
        const auto cooldown = static_cast<std::size_t>(k);
        std::vector<std::vector<int>> ways(playlist_length + 1, std::vector<int>(song_count + 1, 0));
        ways[0][0] = 1;

        for (std::size_t length = 1; length <= playlist_length; ++length) {
            const std::size_t max_distinct = std::min(length, song_count);
            for (std::size_t distinct = 1; distinct <= max_distinct; ++distinct) {
                const std::int64_t new_song_ways = static_cast<std::int64_t>(ways[length - 1][distinct - 1]) * static_cast<std::int64_t>(song_count - distinct + 1);
                std::int64_t repeat_ways = 0;
                if (distinct > cooldown) {
                    repeat_ways = static_cast<std::int64_t>(ways[length - 1][distinct]) * static_cast<std::int64_t>(distinct - cooldown);
                }

                ways[length][distinct] = static_cast<int>((new_song_ways + repeat_ways) % playlist_modulus);
            }
        }

        return ways[playlist_length][song_count];
    }
};
