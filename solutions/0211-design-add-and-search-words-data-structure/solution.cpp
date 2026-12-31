#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;
constexpr char wildcard = '.';

// 位图节点：bit 0..25 表示存在对应子节点，bit 26 表示单词结尾；子节点指针按字母序紧凑存放在共享池中
class CompactTrie {
public:
    CompactTrie() {
        nodes_.emplace_back();
    }

    auto insert(const std::string_view word, const bool reversed) -> void {
        std::int32_t node_index = 0;
        const std::size_t length = word.size();
        for (std::size_t depth = 0; depth < length; ++depth) {
            const std::size_t position = reversed ? length - 1 - depth : depth;
            node_index = ensure_child(node_index, static_cast<std::uint32_t>(word[position] - 'a'));
        }

        nodes_[static_cast<std::size_t>(node_index)].bitmap |= terminal_bit;
    }

    [[nodiscard]] auto contains(const std::string_view word) const -> bool {
        std::int32_t node_index = 0;
        for (const char letter : word) {
            const std::int32_t child = child_at(nodes_[static_cast<std::size_t>(node_index)], letter);
            if (child == no_child) {
                return false;
            }
            node_index = child;
        }

        return (nodes_[static_cast<std::size_t>(node_index)].bitmap & terminal_bit) != 0;
    }

    [[nodiscard]] auto matches(const std::string_view pattern, const bool reversed) const -> bool {
        return matches_from(0, pattern, 0, reversed);
    }

private:
    struct Node {
        std::uint32_t block = 0;
        std::uint32_t bitmap = 0;
    };

    static constexpr std::uint32_t terminal_bit = std::uint32_t{1} << alphabet_size;
    static constexpr std::uint32_t letter_mask = terminal_bit - 1U;
    static constexpr std::int32_t no_child = -1;

    [[nodiscard]] auto child_at(const Node& node, const char letter) const -> std::int32_t {
        const std::uint32_t flag = std::uint32_t{1} << static_cast<std::uint32_t>(letter - 'a');
        if ((node.bitmap & flag) == 0) {
            return no_child;
        }

        const auto rank = static_cast<std::uint32_t>(std::popcount(node.bitmap & (flag - 1U)));
        return children_[static_cast<std::size_t>(node.block) + rank];
    }

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): 参数依次是节点下标与字母槽位，仅 insert 一处调用
    auto ensure_child(const std::int32_t node_index, const std::uint32_t slot) -> std::int32_t {
        Node& node = nodes_[static_cast<std::size_t>(node_index)];
        const std::uint32_t flag = std::uint32_t{1} << slot;
        const auto rank = static_cast<std::uint32_t>(std::popcount(node.bitmap & (flag - 1U)));
        if ((node.bitmap & flag) != 0) {
            return children_[static_cast<std::size_t>(node.block) + rank];
        }

        const auto child_index = static_cast<std::int32_t>(nodes_.size());
        nodes_.emplace_back();
        // nodes_ 扩容后原引用失效，重新取节点引用
        Node& grown = nodes_[static_cast<std::size_t>(node_index)];
        const auto count = static_cast<std::uint32_t>(std::popcount(grown.bitmap & letter_mask));
        const std::uint32_t capacity = count == 0 ? 0U : std::bit_ceil(count);
        const std::uint32_t required = std::bit_ceil(count + 1U);
        std::uint32_t block = grown.block;
        if (required > capacity) {
            block = static_cast<std::uint32_t>(children_.size());
            children_.resize(children_.size() + required, 0);
            if (count > 0) {
                std::copy_n(children_.begin() + static_cast<std::ptrdiff_t>(grown.block), count,
                    children_.begin() + static_cast<std::ptrdiff_t>(block));
            }
            grown.block = block;
        }

        const auto base = static_cast<std::size_t>(block);
        for (std::uint32_t move = count; move > rank; --move) {
            children_[base + move] = children_[base + move - 1U];
        }
        children_[base + rank] = child_index;
        grown.bitmap |= flag;
        return child_index;
    }

    [[nodiscard]] auto matches_from(const std::int32_t node_index, const std::string_view pattern,
        const std::size_t depth, const bool reversed) const -> bool {
        const std::size_t length = pattern.size();
        const Node& node = nodes_[static_cast<std::size_t>(node_index)];
        if (depth == length) {
            return (node.bitmap & terminal_bit) != 0;
        }

        const char token = reversed ? pattern[length - 1 - depth] : pattern[depth];
        if (token != wildcard) {
            const std::int32_t child = child_at(node, token);
            return child != no_child && matches_from(child, pattern, depth + 1, reversed);
        }

        std::uint32_t pending = node.bitmap & letter_mask;
        if (pending == 0) {
            return false;
        }
        const auto first_slot = static_cast<std::uint32_t>(std::countr_zero(pending));
        auto rank = static_cast<std::uint32_t>(std::popcount(node.bitmap & ((std::uint32_t{1} << first_slot) - 1U)));
        const auto base = static_cast<std::size_t>(node.block);
        while (pending != 0) {
            pending &= pending - 1U;
            if (matches_from(children_[base + rank], pattern, depth + 1, reversed)) {
                return true;
            }
            ++rank;
        }

        return false;
    }

    std::vector<Node> nodes_;
    std::vector<std::int32_t> children_;
};

}  // namespace

class WordDictionary {
public:
    WordDictionary() = default;

    auto addWord(const std::string& word) -> void {
        forward_trie_.insert(word, false);
        reverse_trie_.insert(word, true);
    }

    auto search(const std::string& word) -> bool {
        const std::string_view pattern = word;
        std::size_t leading = 0;
        while (leading < pattern.size() && pattern[leading] != wildcard) {
            ++leading;
        }
        if (leading == pattern.size()) {
            return forward_trie_.contains(pattern);
        }

        std::size_t trailing = 0;
        while (pattern[pattern.size() - 1 - trailing] != wildcard) {
            ++trailing;
        }
        // 通配符处的分支随通配符个数指数放大：正向要沿尾段逐个验证候选，反向要沿首段逐个验证，取固定段较短的一端展开
        if (leading < trailing) {
            return reverse_trie_.matches(pattern, true);
        }
        return forward_trie_.matches(pattern, false);
    }

private:
    CompactTrie forward_trie_;
    CompactTrie reverse_trie_;
};
