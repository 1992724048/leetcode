namespace {

constexpr int first_position = 1;

struct SearchState {
    int limit;
    int used_mask;
    int arrangements;
};

void place_value(int position, SearchState& state) {
    if (position > state.limit) {
        ++state.arrangements;
        return;
    }

    for (int value = first_position; value <= state.limit; ++value) {
        const int bit = 1 << value;
        if ((state.used_mask & bit) != 0) {
            continue;
        }
        if (value % position != 0 && position % value != 0) {
            continue;
        }

        state.used_mask |= bit;
        place_value(position + 1, state);
        state.used_mask &= ~bit;
    }
}

}  // namespace

class Solution {
public:
    auto countArrangement(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function with parameter name n
        SearchState state{.limit = n, .used_mask = 0, .arrangements = 0};
        place_value(first_position, state);
        return state.arrangements;
    }
};
