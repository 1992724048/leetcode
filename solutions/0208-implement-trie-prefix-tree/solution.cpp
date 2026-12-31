#include <array>
#include <cstddef>
#include <string>
#include <vector>

class Trie {
private:
    struct Node {
        static constexpr std::size_t alphabet_size = 26;
        static constexpr int no_child = -1;

        std::array<int, alphabet_size> children;
        bool is_end = false;

        Node() {
            children.fill(no_child);
        }
    };

public:
    Trie() : nodes_(1) {}

    auto insert(std::string word) -> void {  // NOLINT(performance-unnecessary-value-param): LeetCode template requires a by-value parameter
        std::size_t node_index = 0;
        for (const char letter : word) {
            const auto slot = static_cast<std::size_t>(letter - 'a');
            int next_index = nodes_.at(node_index).children.at(slot);
            if (next_index == Node::no_child) {
                next_index = static_cast<int>(nodes_.size());
                nodes_.emplace_back();
                nodes_.at(node_index).children.at(slot) = next_index;
            }

            node_index = static_cast<std::size_t>(next_index);
        }

        nodes_.at(node_index).is_end = true;
    }

    auto search(std::string word) -> bool {  // NOLINT(performance-unnecessary-value-param): LeetCode template requires a by-value parameter
        const int node_index = find_node(word);
        return node_index != Node::no_child && nodes_.at(static_cast<std::size_t>(node_index)).is_end;
    }

    auto startsWith(std::string prefix) -> bool {  // NOLINT(performance-unnecessary-value-param): LeetCode template requires a by-value parameter
        return find_node(prefix) != Node::no_child;
    }

private:
    [[nodiscard]] auto find_node(const std::string& text) const -> int {
        std::size_t node_index = 0;
        for (const char letter : text) {
            const auto slot = static_cast<std::size_t>(letter - 'a');
            const int next_index = nodes_.at(node_index).children.at(slot);
            if (next_index == Node::no_child) {
                return Node::no_child;
            }

            node_index = static_cast<std::size_t>(next_index);
        }

        return static_cast<int>(node_index);
    }

    std::vector<Node> nodes_;
};
