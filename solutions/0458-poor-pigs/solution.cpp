class Solution {
public:
    auto poorPigs(int buckets, int minutesToDie, int minutesToTest) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the (minutesToDie, minutesToTest) parameter order
        const int states_per_pig = (minutesToTest / minutesToDie) + 1;
        int pigs = 0;
        int distinguishable = 1;

        while (distinguishable < buckets) {
            distinguishable *= states_per_pig;
            ++pigs;
        }

        return pigs;
    }
};
