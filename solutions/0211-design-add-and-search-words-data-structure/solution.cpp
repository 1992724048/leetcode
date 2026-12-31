#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <vector>

class WordDictionary {
private:
    static constexpr std::size_t alphabet_size = 26;
    static constexpr int no_child = -1;
    static constexpr char wildcard = '.';

    struct TrieNode {
        std::array<int, alphabet_size> children{};
        bool is_word_end = false;

        TrieNode() {
            children.fill(no_child);
        }
    };

public:
    WordDictionary() {
        nodes_.emplace_back();
    }

    auto addWord(const std::string& word) -> void {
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

        nodes_[static_cast<std::size_t>(node_index)].is_word_end = true;
    }

    auto search(const std::string& word) -> bool {
        return matches_from(0, word, 0);
    }

private:
    [[nodiscard]] auto matches_from(int node_index, const std::string& pattern, std::size_t position) const -> bool {
        const auto node_position = static_cast<std::size_t>(node_index);
        if (position == pattern.size()) {
            return nodes_[node_position].is_word_end;
        }

        const TrieNode& node = nodes_[node_position];
        const char token = pattern[position];
        if (token != wildcard) {
            const int child = node.children.at(static_cast<std::size_t>(token - 'a'));
            return child != no_child && matches_from(child, pattern, position + 1);
        }

        return std::ranges::any_of(node.children, [&](const int child) -> bool {
            return child != no_child && matches_from(child, pattern, position + 1);
        });
    }

    std::vector<TrieNode> nodes_;
};
