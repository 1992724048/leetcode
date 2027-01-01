#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace {

constexpr int kMaxPeople = 60;
constexpr int kMaxSkills = 16;
constexpr int kMemoSize = 512;
constexpr int kSlotCount = 64;
constexpr int kDedupSize = 128;
constexpr unsigned kCharBits = 7U;
constexpr unsigned kEvenFoldShift = 32U;
constexpr unsigned kOddFoldShift = 17U;
constexpr std::uint32_t kSlotMask = static_cast<std::uint32_t>(kSlotCount - 1);
constexpr std::uint32_t kDedupMask = static_cast<std::uint32_t>(kDedupSize - 1);
constexpr std::uint32_t kHashMultiplier = 2654435761U;
constexpr unsigned kDedupShift = 25U;
constexpr unsigned kMemoShift = 23U;
constexpr std::uint32_t kInvalidMask = 0xFFFFFFFFU;

struct SkillCode {
    std::uint64_t even;
    std::uint64_t odd;
};

auto encode_skill(const std::string& text) -> SkillCode {
    const char* data = text.data();
    const std::size_t length = text.size();
    const std::size_t pairs = length >> 1U;
    std::uint64_t even = 0;
    std::uint64_t odd = 0;
    for (std::size_t index = 0; index < pairs; ++index) {
        even = (even << kCharBits) | static_cast<std::uint64_t>(static_cast<unsigned char>(data[2U * index]));
        odd = (odd << kCharBits) | static_cast<std::uint64_t>(static_cast<unsigned char>(data[(2U * index) + 1U]));
    }
    if ((length & 1U) != 0U) {
        even = (even << kCharBits) | static_cast<std::uint64_t>(static_cast<unsigned char>(data[length - 1U]));
    }
    return SkillCode{.even = even, .odd = odd};
}

auto code_slot(const SkillCode& code) -> std::uint32_t {
    const std::uint64_t mixed = code.even ^ (code.even >> kEvenFoldShift) ^ code.odd ^ (code.odd >> kOddFoldShift);
    return static_cast<std::uint32_t>(mixed & kSlotMask);
}

struct SkillTable {
    std::array<SkillCode, kMaxSkills> codes{};
    std::array<int, kSlotCount> slots{};
};

auto build_skill_table(const std::vector<std::string>& req_skills) -> SkillTable {
    SkillTable table;
    int* slots = table.slots.data();
    SkillCode* codes = table.codes.data();
    std::fill(slots, slots + kSlotCount, -1);
    for (std::size_t index = 0; index < req_skills.size(); ++index) {
        const SkillCode code = encode_skill(req_skills[index]);
        codes[index] = code;
        std::uint32_t slot = code_slot(code);
        while (slots[slot] != -1) {
            slot = (slot + 1U) & kSlotMask;
        }
        slots[slot] = static_cast<int>(index);
    }
    return table;
}

auto lookup_skill(const std::string& text, const SkillTable& table) -> int {
    const int* slots = table.slots.data();
    const SkillCode* codes = table.codes.data();
    const SkillCode code = encode_skill(text);
    std::uint32_t slot = code_slot(code);
    while (true) {
        const int index = slots[slot];
        if (index < 0) {
            return -1;
        }
        const SkillCode& known = codes[index];
        if (known.even == code.even && known.odd == code.odd) {
            return index;
        }
        slot = (slot + 1U) & kSlotMask;
    }
}

struct ReducedProblem {
    std::array<std::uint32_t, kMaxPeople> masks{};
    std::array<int, kMaxPeople> origin{};
    std::array<int, kMaxSkills> team{};
    int team_count = 0;
    int person_count = 0;
    int skill_count = 0;
};

void compress_skills(ReducedProblem& problem, const std::uint32_t keep_mask) {
    std::array<int, kMaxSkills> new_index{};
    int* mapping = new_index.data();
    int next = 0;
    std::uint32_t scan = keep_mask;
    while (scan != 0) {
        const int bit = std::countr_zero(scan);
        scan &= scan - 1U;
        mapping[bit] = next;
        ++next;
    }
    std::uint32_t* masks = problem.masks.data();
    for (int person = 0; person < problem.person_count; ++person) {
        std::uint32_t old_mask = masks[person];
        std::uint32_t new_mask = 0;
        while (old_mask != 0) {
            const int bit = std::countr_zero(old_mask);
            old_mask &= old_mask - 1U;
            if (((keep_mask >> static_cast<std::uint32_t>(bit)) & 1U) != 0U) {
                new_mask |= 1U << static_cast<std::uint32_t>(mapping[bit]);
            }
        }
        masks[person] = new_mask;
    }
    problem.skill_count = next;
}

struct PersonEntry {
    std::uint32_t mask;
    int origin;
    std::uint8_t popcount;
};

void dedupe_uniform_people(ReducedProblem& problem, const PersonEntry* entries) {
    const int count = problem.person_count;
    std::array<std::uint32_t, kDedupSize> keys{};
    std::uint32_t* key_slots = keys.data();
    std::uint32_t* masks = problem.masks.data();
    int* origins = problem.origin.data();
    int kept_count = 0;
    for (int index = 0; index < count; ++index) {
        const PersonEntry& entry = entries[index];
        if (entry.mask == 0) {
            continue;
        }
        std::uint32_t slot = (entry.mask * kHashMultiplier) >> kDedupShift;
        while (key_slots[slot] != 0 && key_slots[slot] != entry.mask) {
            slot = (slot + 1U) & kDedupMask;
        }
        if (key_slots[slot] == 0) {
            key_slots[slot] = entry.mask;
            masks[kept_count] = entry.mask;
            origins[kept_count] = entry.origin;
            ++kept_count;
        }
    }
    problem.person_count = kept_count;
}

auto person_entry_before(const PersonEntry& left, const PersonEntry& right) -> bool {
    if (left.popcount != right.popcount) {
        return left.popcount > right.popcount;
    }
    return left.mask < right.mask;
}

void reduce_mixed_people(ReducedProblem& problem, std::array<PersonEntry, kMaxPeople>& entries) {
    const int count = problem.person_count;
    PersonEntry* entry_list = entries.data();
    std::sort(entry_list, entry_list + count, person_entry_before);
    std::array<PersonEntry, kMaxPeople> kept{};
    PersonEntry* kept_list = kept.data();
    int kept_count = 0;
    std::uint32_t previous_mask = kInvalidMask;
    for (int index = 0; index < count; ++index) {
        const PersonEntry entry = entry_list[index];
        if (entry.mask == previous_mask) {
            continue;
        }
        previous_mask = entry.mask;
        if (entry.mask == 0) {
            continue;
        }
        bool dominated = false;
        for (int probe = 0; probe < kept_count; ++probe) {
            if (kept_list[probe].popcount <= entry.popcount) {
                break;
            }
            if ((entry.mask & kept_list[probe].mask) == entry.mask) {
                dominated = true;
                break;
            }
        }
        if (!dominated) {
            kept_list[kept_count] = entry;
            ++kept_count;
        }
    }
    std::uint32_t* masks = problem.masks.data();
    int* origins = problem.origin.data();
    for (int person = 0; person < kept_count; ++person) {
        masks[person] = kept_list[person].mask;
        origins[person] = kept_list[person].origin;
    }
    problem.person_count = kept_count;
}

void reduce_people(ReducedProblem& problem) {
    const int count = problem.person_count;
    std::array<PersonEntry, kMaxPeople> entries{};
    PersonEntry* entry_list = entries.data();
    const std::uint32_t* masks = problem.masks.data();
    const int* origins = problem.origin.data();
    int min_pop = kMaxSkills;
    int max_pop = 0;
    for (int person = 0; person < count; ++person) {
        const std::uint32_t mask = masks[person];
        const int pop = std::popcount(mask);
        min_pop = std::min(min_pop, pop);
        max_pop = std::max(max_pop, pop);
        entry_list[person] = PersonEntry{
            .mask = mask,
            .origin = origins[person],
            .popcount = static_cast<std::uint8_t>(pop),
        };
    }
    if (min_pop == max_pop) {
        dedupe_uniform_people(problem, entry_list);
    } else {
        reduce_mixed_people(problem, entries);
    }
}

void build_cover(const std::uint32_t* masks, const int person_count, std::uint64_t* cover) {
    for (int person = 0; person < person_count; ++person) {
        std::uint32_t bits = masks[person];
        while (bits != 0) {
            const int bit = std::countr_zero(bits);
            bits &= bits - 1U;
            cover[bit] |= 1ULL << static_cast<unsigned>(person);
        }
    }
}

auto redundant_skill_mask(const std::uint64_t* cover, const int skill_count) -> std::uint32_t {
    std::uint32_t keep = 0;
    for (int bit = 0; bit < skill_count; ++bit) {
        const std::uint64_t own = cover[bit];
        bool redundant = false;
        for (int other = 0; other < skill_count; ++other) {
            if (other == bit) {
                continue;
            }
            const std::uint64_t other_cover = cover[other];
            if ((other_cover & ~own) == 0 && (other_cover != own || other < bit)) {
                redundant = true;
                break;
            }
        }
        if (!redundant) {
            keep |= 1U << static_cast<std::uint32_t>(bit);
        }
    }
    return keep;
}

auto forced_person_mask(const std::uint64_t* cover, const int skill_count) -> std::uint64_t {
    std::uint64_t forced = 0;
    for (int bit = 0; bit < skill_count; ++bit) {
        const std::uint64_t own = cover[bit];
        if (std::popcount(own) == 1) {
            forced |= own;
        }
    }
    return forced;
}

void extract_forced_people(ReducedProblem& problem, const std::uint64_t forced) {
    std::uint32_t* masks = problem.masks.data();
    int* origins = problem.origin.data();
    int* team = problem.team.data();
    const int count = problem.person_count;
    std::uint32_t covered = 0;
    for (int person = 0; person < count; ++person) {
        if (((forced >> static_cast<unsigned>(person)) & 1ULL) != 0ULL) {
            team[problem.team_count] = origins[person];
            ++problem.team_count;
            covered |= masks[person];
        }
    }
    int kept = 0;
    for (int person = 0; person < count; ++person) {
        if (((forced >> static_cast<unsigned>(person)) & 1ULL) == 0ULL) {
            masks[kept] = masks[person];
            origins[kept] = origins[person];
            ++kept;
        }
    }
    problem.person_count = kept;
    const std::uint32_t full = (1U << static_cast<std::uint32_t>(problem.skill_count)) - 1U;
    compress_skills(problem, full & ~covered);
}

void reduce_problem(ReducedProblem& problem) {
    while (true) {
        reduce_people(problem);
        if (problem.skill_count == 0 || problem.person_count == 0) {
            return;
        }
        std::array<std::uint64_t, kMaxSkills> cover{};
        std::uint64_t* cover_list = cover.data();
        build_cover(problem.masks.data(), problem.person_count, cover_list);
        const std::uint32_t full = (1U << static_cast<std::uint32_t>(problem.skill_count)) - 1U;
        const std::uint32_t keep = redundant_skill_mask(cover_list, problem.skill_count);
        if (keep != full) {
            compress_skills(problem, keep);
            continue;
        }
        const std::uint64_t forced = forced_person_mask(cover_list, problem.skill_count);
        if (forced != 0) {
            extract_forced_people(problem, forced);
            continue;
        }
        return;
    }
}

struct SearchState {
    const ReducedProblem* problem = nullptr;
    std::array<std::uint8_t, kMaxSkills> degrees{};
    std::array<std::uint8_t, static_cast<std::size_t>(kMaxSkills) * static_cast<std::size_t>(kMaxPeople)> candidates{};
    std::array<std::uint8_t, kMemoSize> failed_budget{};
    std::array<std::uint16_t, kMemoSize> failed_remaining{};
    std::array<int, kMaxSkills> path{};
    int found_count = 0;
    std::uint8_t max_cover = 0;
};

auto dfs_search(SearchState& state, const std::uint32_t remaining, const int budget) -> bool {
    if (remaining == 0) {
        return true;
    }
    if (std::popcount(remaining) > (budget * static_cast<int>(state.max_cover))) {
        return false;
    }
    const std::uint32_t memo_slot = (remaining * kHashMultiplier) >> kMemoShift;
    std::uint8_t* failed_budget = state.failed_budget.data();
    std::uint16_t* failed_remaining = state.failed_remaining.data();
    const auto budget_byte = static_cast<std::uint8_t>(budget);
    if (failed_budget[memo_slot] >= budget_byte && failed_remaining[memo_slot] == static_cast<std::uint16_t>(remaining)) {
        return false;
    }

    const std::uint8_t* degrees = state.degrees.data();
    int best_bit = -1;
    int best_degree = kMaxPeople + 1;
    std::uint32_t scan = remaining;
    while (scan != 0) {
        const int bit = std::countr_zero(scan);
        scan &= scan - 1U;
        const int degree = degrees[bit];
        if (degree < best_degree) {
            best_degree = degree;
            best_bit = bit;
            if (degree == 1) {
                break;
            }
        }
    }

    const std::uint8_t* list = state.candidates.data() + (static_cast<std::size_t>(best_bit) * kMaxPeople);
    const std::uint32_t* masks = state.problem->masks.data();
    int* path = state.path.data();
    for (int index = 0; index < best_degree; ++index) {
        const int person = list[index];
        const std::uint32_t next = remaining & ~masks[person];
        if (next == 0) {
            path[state.found_count] = person;
            ++state.found_count;
            return true;
        }
        if (budget > 1 && dfs_search(state, next, budget - 1)) {
            path[state.found_count] = person;
            ++state.found_count;
            return true;
        }
    }
    failed_remaining[memo_slot] = static_cast<std::uint16_t>(remaining);
    failed_budget[memo_slot] = budget_byte;
    return false;
}

auto disjoint_skill_bound(const std::uint64_t* cover, const int skill_count) -> int {
    std::array<int, kMaxSkills> degrees{};
    int* degree_list = degrees.data();
    for (int bit = 0; bit < skill_count; ++bit) {
        degree_list[bit] = std::popcount(cover[bit]);
    }
    std::array<int, kMaxSkills> order{};
    int* order_list = order.data();
    for (int bit = 0; bit < skill_count; ++bit) {
        order_list[bit] = bit;
    }
    for (int index = 1; index < skill_count; ++index) {
        const int key = order_list[index];
        int move = index - 1;
        while (move >= 0 && degree_list[order_list[move]] > degree_list[key]) {
            order_list[move + 1] = order_list[move];
            --move;
        }
        order_list[move + 1] = key;
    }
    std::uint64_t used = 0;
    int disjoint = 0;
    for (int index = 0; index < skill_count; ++index) {
        const std::uint64_t own = cover[order_list[index]];
        if ((own & used) == 0) {
            used |= own;
            ++disjoint;
        }
    }
    return disjoint;
}

void build_candidates(SearchState& state, const std::uint64_t* cover, const int skill_count) {
    std::uint8_t* degrees = state.degrees.data();
    std::uint8_t* candidates = state.candidates.data();
    for (int bit = 0; bit < skill_count; ++bit) {
        std::uint64_t persons_mask = cover[bit];
        int degree = 0;
        std::uint8_t* list = candidates + (static_cast<std::size_t>(bit) * kMaxPeople);
        while (persons_mask != 0) {
            const int person = std::countr_zero(persons_mask);
            persons_mask &= persons_mask - 1ULL;
            list[degree] = static_cast<std::uint8_t>(person);
            ++degree;
        }
        degrees[bit] = static_cast<std::uint8_t>(degree);
    }
}

auto solve_reduced(ReducedProblem& problem) -> void {
    const int person_count = problem.person_count;
    const int skill_count = problem.skill_count;
    if (skill_count == 0) {
        return;
    }
    if (person_count <= 1) {
        if (person_count == 1) {
            problem.team[0] = problem.origin[0];
            problem.team_count = 1;
        }
        return;
    }

    const std::uint32_t* masks = problem.masks.data();
    const int* origins = problem.origin.data();
    const std::uint32_t full = (1U << static_cast<std::uint32_t>(skill_count)) - 1U;

    int max_cover = 0;
    for (int person = 0; person < person_count; ++person) {
        max_cover = std::max(max_cover, std::popcount(masks[person]));
    }

    std::array<std::uint64_t, kMaxSkills> cover{};
    std::uint64_t* cover_list = cover.data();
    build_cover(masks, person_count, cover_list);

    int lower_bound = (std::popcount(full) + max_cover - 1) / max_cover;
    lower_bound = std::max(lower_bound, disjoint_skill_bound(cover_list, skill_count));

    SearchState state;
    state.problem = &problem;
    state.max_cover = static_cast<std::uint8_t>(max_cover);
    build_candidates(state, cover_list, skill_count);

    int* team = problem.team.data();
    const int* path = state.path.data();
    for (int limit = lower_bound; limit <= skill_count; ++limit) {
        if (!dfs_search(state, full, limit)) {
            continue;
        }
        for (int index = 0; index < state.found_count; ++index) {
            team[problem.team_count] = origins[path[index]];
            ++problem.team_count;
        }
        return;
    }
}

}  // namespace

class Solution {
public:
    auto smallestSufficientTeam(std::vector<std::string>& req_skills, std::vector<std::vector<std::string>>& people) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int skill_count = static_cast<int>(req_skills.size());
        const auto table = build_skill_table(req_skills);

        ReducedProblem problem;
        problem.skill_count = skill_count;
        std::uint32_t* masks = problem.masks.data();
        int* origins = problem.origin.data();
        for (std::size_t person = 0; person < people.size(); ++person) {
            std::uint32_t mask = 0;
            for (const std::string& skill : people[person]) {
                const int index = lookup_skill(skill, table);
                if (index >= 0) {
                    mask |= 1U << static_cast<std::uint32_t>(index);
                }
            }
            masks[person] = mask;
            origins[person] = static_cast<int>(person);
        }
        problem.person_count = static_cast<int>(people.size());

        reduce_problem(problem);
        solve_reduced(problem);

        const int* selected = problem.team.data();
        std::vector<int> team;
        team.reserve(static_cast<std::size_t>(problem.team_count));
        for (int index = 0; index < problem.team_count; ++index) {
            team.push_back(selected[index]);
        }
        return team;
    }
};
