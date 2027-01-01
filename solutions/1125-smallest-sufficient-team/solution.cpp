#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto smallestSufficientTeam(std::vector<std::string>& req_skills, std::vector<std::vector<std::string>>& people) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int skill_count = static_cast<int>(req_skills.size());
        std::unordered_map<std::string, std::uint32_t> skill_index;
        skill_index.reserve(req_skills.size());
        for (int index = 0; index < skill_count; ++index) {
            skill_index.emplace(req_skills[static_cast<std::size_t>(index)], static_cast<std::uint32_t>(index));
        }

        const std::uint32_t state_count = 1U << static_cast<std::uint32_t>(skill_count);
        const int unreachable = std::numeric_limits<int>::max();
        const auto state_slots = static_cast<std::size_t>(state_count);
        std::vector<int> team_size(state_slots, unreachable);
        std::vector<int> previous_state(state_slots, -1);
        std::vector<int> chosen_person(state_slots, -1);
        team_size[0] = 0;

        for (std::size_t person = 0; person < people.size(); ++person) {
            std::uint32_t skills = 0;
            for (const std::string& skill : people[person]) {
                const auto found = skill_index.find(skill);
                if (found != skill_index.end()) {
                    skills |= 1U << found->second;
                }
            }
            if (skills == 0) {
                continue;
            }

            for (std::uint32_t state = 0; state < state_count; ++state) {
                const auto current_slot = static_cast<std::size_t>(state);
                if (team_size[current_slot] == unreachable) {
                    continue;
                }
                const std::uint32_t combined = state | skills;
                const auto combined_slot = static_cast<std::size_t>(combined);
                const int candidate = team_size[current_slot] + 1;
                if (candidate < team_size[combined_slot]) {
                    team_size[combined_slot] = candidate;
                    previous_state[combined_slot] = static_cast<int>(state);
                    chosen_person[combined_slot] = static_cast<int>(person);
                }
            }
        }

        std::vector<int> team;
        std::uint32_t state = state_count - 1;
        while (state != 0) {
            const auto slot = static_cast<std::size_t>(state);
            team.push_back(chosen_person[slot]);
            state = static_cast<std::uint32_t>(previous_state[slot]);
        }

        return team;
    }
};
