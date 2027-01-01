#include <algorithm>
#include <cstddef>
#include <vector>

class TopVotedCandidate {
public:
    TopVotedCandidate(std::vector<int>& persons, std::vector<int>& times)  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the parameter order
        : times_(times) {
        const std::size_t vote_count = persons.size();
        std::vector<int> vote_counts(vote_count, 0);
        leaders_.resize(vote_count);

        int leader = -1;
        int leader_votes = 0;
        for (std::size_t index = 0; index < vote_count; ++index) {
            const int candidate = persons[index];
            const auto candidate_index = static_cast<std::size_t>(candidate);
            ++vote_counts[candidate_index];
            if (vote_counts[candidate_index] >= leader_votes) {
                leader = candidate;
                leader_votes = vote_counts[candidate_index];
            }
            leaders_[index] = leader;
        }
    }

    [[nodiscard]] auto q(int query_time) const -> int {
        const auto boundary = std::ranges::upper_bound(times_, query_time);
        const auto offset = static_cast<std::size_t>(boundary - times_.begin());
        return leaders_[offset - 1];
    }

private:
    std::vector<int> times_;
    std::vector<int> leaders_;
};
