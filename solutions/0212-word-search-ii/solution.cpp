#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class Solution {
public:
    auto findWords(std::vector<std::vector<char>>& board, std::vector<std::string>& words) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        nodes_.clear();
        nodes_.emplace_back();
        for (std::size_t index = 0; index < words.size(); ++index) {
            insert_word(words[index], static_cast<int>(index));
        }

        found_.clear();
        const std::size_t row_count = board.size();
        const std::size_t column_count = board[0].size();
        std::vector<std::uint8_t> visited(row_count * column_count, 0);
        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t column = 0; column < column_count; ++column) {
                const auto slot = static_cast<std::size_t>(board[row][column] - 'a');
                const int child = nodes_[0].children.at(slot);
                if (child != no_child) {
                    search_from(child, Cell{.row = row, .column = column}, board, words, visited);
                }
            }
        }

        return found_;
    }

private:
    static constexpr std::size_t alphabet_size = 26;
    static constexpr int no_child = -1;
    static constexpr int no_word = -1;

    struct TrieNode {
        std::array<int, alphabet_size> children{};
        int word_index = no_word;

        TrieNode() {
            children.fill(no_child);
        }
    };

    struct Cell {
        std::size_t row;
        std::size_t column;
    };

    struct Step {
        int row_delta;
        int column_delta;
    };

    static constexpr std::array<Step, 4> search_steps{
        Step{.row_delta = 1, .column_delta = 0},
        Step{.row_delta = -1, .column_delta = 0},
        Step{.row_delta = 0, .column_delta = 1},
        Step{.row_delta = 0, .column_delta = -1},
    };

    auto insert_word(const std::string& word, int word_index) -> void {
        int node_index = 0;
        for (const char letter : word) {
            const auto slot = static_cast<std::size_t>(letter - 'a');
            const auto node_position = static_cast<std::size_t>(node_index);
            const int existing_child = nodes_[node_position].children.at(slot);
            if (existing_child != no_child) {
                node_index = existing_child;
                continue;
            }

            const int new_index = static_cast<int>(nodes_.size());
            nodes_[node_position].children.at(slot) = new_index;
            nodes_.emplace_back();
            node_index = new_index;
        }

        nodes_[static_cast<std::size_t>(node_index)].word_index = word_index;
    }

    auto search_from(int node_index, Cell cell, const std::vector<std::vector<char>>& board, const std::vector<std::string>& words, std::vector<std::uint8_t>& visited) -> bool {
        const std::size_t column_count = board[0].size();
        const std::size_t cell_index = (cell.row * column_count) + cell.column;
        visited[cell_index] = 1;

        const auto node_position = static_cast<std::size_t>(node_index);
        if (nodes_[node_position].word_index != no_word) {
            const auto word_position = static_cast<std::size_t>(nodes_[node_position].word_index);
            found_.push_back(words[word_position]);
            nodes_[node_position].word_index = no_word;
        }

        for (const Step& step : search_steps) {
            const int next_row = static_cast<int>(cell.row) + step.row_delta;
            const int next_column = static_cast<int>(cell.column) + step.column_delta;
            if (next_row < 0 || next_column < 0) {
                continue;
            }

            const auto neighbor_row = static_cast<std::size_t>(next_row);
            const auto neighbor_column = static_cast<std::size_t>(next_column);
            if (neighbor_row >= board.size() || neighbor_column >= column_count) {
                continue;
            }

            const std::size_t neighbor_cell = (neighbor_row * column_count) + neighbor_column;
            if (visited[neighbor_cell] != 0) {
                continue;
            }

            const auto slot = static_cast<std::size_t>(board[neighbor_row][neighbor_column] - 'a');
            const int child = nodes_[node_position].children.at(slot);
            if (child == no_child) {
                continue;
            }

            const Cell neighbor{.row = neighbor_row, .column = neighbor_column};
            if (!search_from(child, neighbor, board, words, visited)) {
                nodes_[node_position].children.at(slot) = no_child;
            }
        }

        visited[cell_index] = 0;
        return std::ranges::any_of(nodes_[node_position].children, [](const int child) -> bool {
            return child != no_child;
        });
    }

    std::vector<TrieNode> nodes_;
    std::vector<std::string> found_;
};
