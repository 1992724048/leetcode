#include <cstddef>
#include <vector>

class Solution {
public:
    auto loudAndRich(std::vector<std::vector<int>>& richer, std::vector<int>& quiet) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = quiet.size();
        std::vector<std::vector<int>> richer_people(count);
        for (const std::vector<int>& relation : richer) {
            richer_people[static_cast<std::size_t>(relation[1])].push_back(relation[0]);
        }

        std::vector<int> answer(count, -1);
        for (std::size_t person = 0; person < count; ++person) {
            find_quietest(richer_people, quiet, answer, static_cast<int>(person));
        }

        return answer;
    }

private:
    static auto find_quietest(const std::vector<std::vector<int>>& richer_people, const std::vector<int>& quiet, std::vector<int>& answer, int person) -> int {
        if (answer[static_cast<std::size_t>(person)] != -1) {
            return answer[static_cast<std::size_t>(person)];
        }

        int best = person;
        for (const int richer_person : richer_people[static_cast<std::size_t>(person)]) {
            const int candidate = find_quietest(richer_people, quiet, answer, richer_person);
            if (quiet[static_cast<std::size_t>(candidate)] < quiet[static_cast<std::size_t>(best)]) {
                best = candidate;
            }
        }

        answer[static_cast<std::size_t>(person)] = best;
        return best;
    }
};
