#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <vector>

class StreamChecker {
public:
    explicit StreamChecker(std::vector<std::string>& words) {
        trie_.emplace_back();
        for (const std::string& word : words) {
            insert_reversed(word);
        }
    }

    auto query(char letter) -> bool {
        history_.push_back(letter);

        std::size_t node = 0;
        const std::size_t newest = history_.size() - 1;
        for (std::size_t depth = 0; depth < history_.size() && depth < max_word_length_; ++depth) {
            const auto slot = static_cast<std::size_t>(history_[newest - depth] - 'a');
            const int child = trie_[node].children.at(slot);
            if (child < 0) {
                return false;
            }

            node = static_cast<std::size_t>(child);
            if (trie_[node].terminal) {
                return true;
            }
        }

        return false;
    }

private:
    static constexpr std::size_t kAlphabetSize = 26;
    static constexpr int kMissingChild = -1;

    struct TrieNode {
        std::array<int, kAlphabetSize> children;
        bool terminal = false;

        TrieNode() {
            children.fill(kMissingChild);
        }
    };

    auto insert_reversed(const std::string& word) -> void {
        std::size_t node = 0;
        for (std::size_t index = word.size(); index > 0; --index) {
            const auto slot = static_cast<std::size_t>(word[index - 1] - 'a');
            int child = trie_[node].children.at(slot);
            if (child == kMissingChild) {
                child = static_cast<int>(trie_.size());
                trie_.emplace_back();
                trie_[node].children.at(slot) = child;
            }
            node = static_cast<std::size_t>(child);
        }

        trie_[node].terminal = true;
        max_word_length_ = std::max(max_word_length_, word.size());
    }

    std::vector<TrieNode> trie_;
    std::string history_;
    std::size_t max_word_length_ = 0;
};
