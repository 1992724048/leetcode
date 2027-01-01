#include <cstddef>
#include <queue>
#include <vector>

namespace {

class CatMouseSolver {
public:
    explicit CatMouseSolver(const std::vector<std::vector<int>>& graph)
        : graph_(graph),
          node_count_(static_cast<int>(graph.size())),
          outcome_(static_cast<std::size_t>(node_count_) * static_cast<std::size_t>(node_count_) * 2, 0),
          remaining_(static_cast<std::size_t>(node_count_) * static_cast<std::size_t>(node_count_) * 2, 0) {}

    auto solve() -> int {
        if (node_count_ == 0) {
            return 0;
        }

        initialize_remaining();
        initialize_terminals();
        process_states();
        return outcome_[encode_state(GameState{.mouse = 1, .cat = 2, .turn = 0})];
    }

private:
    struct GameState {
        int mouse;
        int cat;
        int turn;
    };

    [[nodiscard]] auto encode_state(const GameState& state) const -> std::size_t {
        const std::size_t mouse_offset = static_cast<std::size_t>(state.mouse) * static_cast<std::size_t>(node_count_);
        const auto cat_offset = static_cast<std::size_t>(state.cat);
        const std::size_t pair_index = mouse_offset + cat_offset;
        return (pair_index * 2) + static_cast<std::size_t>(state.turn);
    }

    auto initialize_remaining() -> void {
        for (int mouse = 0; mouse < node_count_; ++mouse) {
            for (int cat = 1; cat < node_count_; ++cat) {
                const GameState mouse_turn{.mouse = mouse, .cat = cat, .turn = 0};
                remaining_[encode_state(mouse_turn)] = static_cast<int>(graph_[static_cast<std::size_t>(mouse)].size());

                int cat_moves = 0;
                for (const int next : graph_[static_cast<std::size_t>(cat)]) {
                    if (next != 0) {
                        ++cat_moves;
                    }
                }
                remaining_[encode_state(GameState{.mouse = mouse, .cat = cat, .turn = 1})] = cat_moves;
            }
        }
    }

    auto initialize_terminals() -> void {
        for (int cat = 1; cat < node_count_; ++cat) {
            for (int turn = 0; turn < 2; ++turn) {
                const GameState state{.mouse = 0, .cat = cat, .turn = turn};
                outcome_[encode_state(state)] = 1;
                pending_.push(state);
            }
        }

        for (int mouse = 1; mouse < node_count_; ++mouse) {
            for (int turn = 0; turn < 2; ++turn) {
                const GameState state{.mouse = mouse, .cat = mouse, .turn = turn};
                outcome_[encode_state(state)] = 2;
                pending_.push(state);
            }
        }
    }

    auto relax_predecessor(const GameState& previous_state, int result, bool mover_won) -> void {
        const std::size_t state_index = encode_state(previous_state);
        if (outcome_[state_index] != 0) {
            return;
        }

        if (mover_won) {
            outcome_[state_index] = result;
            pending_.push(previous_state);
            return;
        }

        --remaining_[state_index];
        if (remaining_[state_index] == 0) {
            outcome_[state_index] = result;
            pending_.push(previous_state);
        }
    }

    auto process_states() -> void {
        while (!pending_.empty()) {
            const GameState state = pending_.front();
            pending_.pop();
            const int result = outcome_[encode_state(state)];

            if (state.turn == 1) {
                for (const int previous_mouse : graph_[static_cast<std::size_t>(state.mouse)]) {
                    const GameState previous_state{.mouse = previous_mouse, .cat = state.cat, .turn = 0};
                    relax_predecessor(previous_state, result, result == 1);
                }
            } else {
                for (const int previous_cat : graph_[static_cast<std::size_t>(state.cat)]) {
                    if (previous_cat == 0) {
                        continue;
                    }
                    const GameState previous_state{.mouse = state.mouse, .cat = previous_cat, .turn = 1};
                    relax_predecessor(previous_state, result, result == 2);
                }
            }
        }
    }

    std::vector<std::vector<int>> graph_;
    int node_count_;
    std::vector<int> outcome_;
    std::vector<int> remaining_;
    std::queue<GameState> pending_;
};

}  // namespace

class Solution {
public:
    auto catMouseGame(std::vector<std::vector<int>>& graph) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        CatMouseSolver solver(graph);
        return solver.solve();
    }
};
