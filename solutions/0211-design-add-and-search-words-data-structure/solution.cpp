#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr std::uint32_t alphabet_size = 26;
constexpr char wildcard = '.';

template <typename T>
// NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): 分块池需要运行时大小的未初始化堆数组
using BlockArray = std::unique_ptr<T[]>;

template <typename T>
[[nodiscard]] auto make_block(const std::size_t count) -> BlockArray<T> {
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): 仅此处按运行时块大小分配未初始化数组
    return std::make_unique_for_overwrite<T[]>(count);
}

// 分块字符池：单次追加的标签不跨块，读取端可取得连续指针；块只增不搬移，避免整体扩容拷贝
class CharArena {
public:
    [[nodiscard]] auto append(const std::string_view word, const bool reversed) -> std::uint32_t {
        const auto length = static_cast<std::uint32_t>(word.size());
        if ((next_offset_ & block_mask) + length > block_size) {
            next_offset_ = (next_offset_ & ~block_mask) + block_size;
        }
        const auto base = next_offset_;
        next_offset_ += length;
        const auto block_index = static_cast<std::size_t>(base >> block_shift);
        while (blocks_.size() <= block_index) {
            blocks_.push_back(make_block<char>(block_size));
        }
        char* const destination = blocks_[block_index].get() + (base & block_mask);
        if (reversed) {
            for (std::uint32_t index = 0; index < length; ++index) {
                destination[index] = word[static_cast<std::size_t>(length - 1U - index)];
            }
        } else {
            for (std::uint32_t index = 0; index < length; ++index) {
                destination[index] = word[static_cast<std::size_t>(index)];
            }
        }
        return base;
    }

    [[nodiscard]] auto at(const std::uint32_t offset) const -> char {
        return blocks_[static_cast<std::size_t>(offset >> block_shift)][offset & block_mask];
    }

    [[nodiscard]] auto pointer(const std::uint32_t offset) const -> const char* {
        return blocks_[static_cast<std::size_t>(offset >> block_shift)].get() + (offset & block_mask);
    }

private:
    static constexpr std::uint32_t block_shift = 16;
    static constexpr std::uint32_t block_size = std::uint32_t{1} << block_shift;
    static constexpr std::uint32_t block_mask = block_size - 1U;

    std::vector<BlockArray<char>> blocks_;
    std::uint32_t next_offset_ = 0;
};

struct RadixNode {
    std::uint32_t bitmap;
    std::uint32_t block;
    std::uint32_t label_offset;
    std::uint32_t label_length;
};

// 分块节点池：节点只增不搬移，扩容后既有节点引用仍有效
class RadixNodePool {
public:
    auto add(const RadixNode node) -> std::uint32_t {
        const auto index = count_++;
        const auto offset = index & block_mask;
        if (offset == 0) {
            blocks_.push_back(make_block<RadixNode>(block_size));
            current_ = blocks_.back().get();
        }
        current_[offset] = node;
        return index;
    }

    [[nodiscard]] auto operator[](const std::uint32_t index) const -> const RadixNode& {
        return blocks_[static_cast<std::size_t>(index >> block_shift)][index & block_mask];
    }

    [[nodiscard]] auto operator[](const std::uint32_t index) -> RadixNode& {
        return blocks_[static_cast<std::size_t>(index >> block_shift)][index & block_mask];
    }

private:
    static constexpr std::uint32_t block_shift = 12;
    static constexpr std::uint32_t block_size = std::uint32_t{1} << block_shift;
    static constexpr std::uint32_t block_mask = block_size - 1U;

    std::vector<BlockArray<RadixNode>> blocks_;
    RadixNode* current_ = nullptr;
    std::uint32_t count_ = 0;
};

// 分块子节点下标池：块内连续、不跨块，只增不搬移，避免整表扩容拷贝
class ChildPool {
public:
    [[nodiscard]] auto allocate(const std::uint32_t count) -> std::uint32_t {
        if ((next_ & chunk_mask) + count > chunk_size) {
            next_ = (next_ & ~chunk_mask) + chunk_size;
        }
        const auto base = next_;
        next_ += count;
        const auto chunk_index = static_cast<std::size_t>(base >> chunk_shift);
        while (chunks_.size() <= chunk_index) {
            chunks_.push_back(make_block<std::uint32_t>(chunk_size));
        }
        return base;
    }

    [[nodiscard]] auto at(const std::uint32_t index) const -> std::uint32_t {
        return chunks_[static_cast<std::size_t>(index >> chunk_shift)][index & chunk_mask];
    }

    [[nodiscard]] auto at(const std::uint32_t index) -> std::uint32_t& {
        return chunks_[static_cast<std::size_t>(index >> chunk_shift)][index & chunk_mask];
    }

    [[nodiscard]] auto pointer(const std::uint32_t base) const -> const std::uint32_t* {
        return chunks_[static_cast<std::size_t>(base >> chunk_shift)].get() + (base & chunk_mask);
    }

    [[nodiscard]] auto pointer(const std::uint32_t base) -> std::uint32_t* {
        return chunks_[static_cast<std::size_t>(base >> chunk_shift)].get() + (base & chunk_mask);
    }

private:
    static constexpr std::uint32_t chunk_shift = 12;
    static constexpr std::uint32_t chunk_size = std::uint32_t{1} << chunk_shift;
    static constexpr std::uint32_t chunk_mask = chunk_size - 1U;

    std::vector<BlockArray<std::uint32_t>> chunks_;
    std::uint32_t next_ = 0;
};

// 压缩前缀树（radix）：边标签连续存放在字符池，节点只出现在分叉点与词尾；
// bitmap 的 bit 0..25 表示子节点首字母、bit 26 表示单词结尾，子节点按字母序紧凑存放在共享池
class RadixTrie {
public:
    RadixTrie() {
        nodes_.add(RadixNode{.bitmap = 0, .block = 0, .label_offset = 0, .label_length = 0});
    }

    auto insert(const std::string_view word, const bool reversed) -> void {
        const auto length = word.size();
        const auto base = chars_.append(word, reversed);
        const char* const input = chars_.pointer(base);

        std::uint32_t node_index = 0;
        std::size_t consumed = 0;
        while (true) {
            if (consumed == length) {
                nodes_[node_index].bitmap |= terminal_bit;
                return;
            }

            const auto slot = static_cast<std::uint32_t>(input[consumed] - 'a');
            const Node& node = nodes_[node_index];
            const std::uint32_t flag = std::uint32_t{1} << slot;
            if ((node.bitmap & flag) == 0) {
                const auto leaf = create_node(base + static_cast<std::uint32_t>(consumed),
                    static_cast<std::uint32_t>(length - consumed), true);
                attach_child(node_index, slot, leaf);
                return;
            }

            const auto child = (node.bitmap & dense_bit) != 0
                ? children_.at(node.block + slot)
                : children_.at(node.block
                    + static_cast<std::uint32_t>(std::popcount(node.bitmap & (flag - 1U))));
            const auto child_offset = nodes_[child].label_offset;
            const auto child_length = nodes_[child].label_length;
            const auto remaining = static_cast<std::uint32_t>(length - consumed);
            const auto overlap = child_length < remaining ? child_length : remaining;
            const char* const edge = chars_.pointer(child_offset);
            std::uint32_t matched = 0;
            while (matched < overlap && edge[matched] == input[consumed + matched]) {
                ++matched;
            }
            if (matched == child_length) {
                consumed += child_length;
                node_index = child;
                continue;
            }

            node_index = split_edge(node_index, slot, child, matched);
            consumed += matched;
            if (consumed == length) {
                nodes_[node_index].bitmap |= terminal_bit;
                return;
            }
            const auto next_slot = static_cast<std::uint32_t>(input[consumed] - 'a');
            const auto leaf = create_node(base + static_cast<std::uint32_t>(consumed),
                static_cast<std::uint32_t>(length - consumed), true);
            attach_child(node_index, next_slot, leaf);
            return;
        }
    }

    [[nodiscard]] auto contains(const std::string_view word) const -> bool {
        std::uint32_t node_index = 0;
        std::size_t position = 0;
        const std::size_t length = word.size();
        while (position < length) {
            const auto child = child_at(nodes_[node_index], word[position]);
            if (child == no_child) {
                return false;
            }
            const auto label_length = nodes_[child].label_length;
            if (label_length > length - position) {
                return false;
            }
            const auto label_offset = nodes_[child].label_offset;
            const char* const edge = chars_.pointer(label_offset);
            for (std::uint32_t step = 0; step < label_length; ++step) {
                if (edge[step] != word[position + step]) {
                    return false;
                }
            }
            position += label_length;
            node_index = child;
        }

        return (nodes_[node_index].bitmap & terminal_bit) != 0;
    }

    [[nodiscard]] auto matches(const std::string_view pattern, const bool reversed) const -> bool {
        const std::size_t length = pattern.size();
        const char* const data = pattern.data();
        if (reversed && length > 0) {
            return matches_from(0, data + (length - 1), length, -1);
        }
        return matches_from(0, data, length, 1);
    }

private:
    using Node = RadixNode;

    static constexpr std::uint32_t terminal_bit = std::uint32_t{1} << alphabet_size;
    static constexpr std::uint32_t letter_mask = terminal_bit - 1U;
    static constexpr std::uint32_t dense_bit = terminal_bit << 1U;
    static constexpr std::uint32_t dense_threshold = 6;
    static constexpr std::uint32_t no_child = ~std::uint32_t{0};

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): 依次为边标签起点与长度，调用点均为单行相邻字面量
    auto create_node(const std::uint32_t label_offset, const std::uint32_t label_length,
        const bool terminal) -> std::uint32_t {
        return nodes_.add(Node{
            .bitmap = terminal ? terminal_bit : 0U,
            .block = 0,
            .label_offset = label_offset,
            .label_length = label_length,
        });
    }

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): 调用点固定为 (父节点, 字母槽位, 子节点)
    auto attach_child(const std::uint32_t parent, const std::uint32_t slot,
        const std::uint32_t child) -> void {
        Node& node = nodes_[parent];
        const std::uint32_t flag = std::uint32_t{1} << slot;
        if ((node.bitmap & dense_bit) != 0) {
            children_.at(node.block + slot) = child;
            node.bitmap |= flag;
            return;
        }

        const auto count = static_cast<std::uint32_t>(std::popcount(node.bitmap & letter_mask));
        if (count == 0) {
            const auto block = children_.allocate(1);
            children_.at(block) = child;
            node.block = block;
            node.bitmap |= flag;
            return;
        }
        if (count >= dense_threshold) {
            convert_to_dense(node, slot, child);
            node.bitmap |= flag | dense_bit;
            return;
        }

        const auto rank = static_cast<std::uint32_t>(std::popcount(node.bitmap & (flag - 1U)));
        const std::uint32_t required = std::bit_ceil(count + 1U);
        const std::uint32_t capacity = std::bit_ceil(count);
        std::uint32_t block = node.block;
        if (required > capacity) {
            block = children_.allocate(required);
            std::uint32_t* const target = children_.pointer(block);
            const std::uint32_t* const source = children_.pointer(node.block);
            for (std::uint32_t move = 0; move < count; ++move) {
                target[move] = source[move];
            }
            node.block = block;
        }

        std::uint32_t* const entries = children_.pointer(block);
        for (std::uint32_t move = count; move > rank; --move) {
            entries[move] = entries[move - 1U];
        }
        entries[rank] = child;
        node.bitmap |= flag;
    }

    // 子节点数达到阈值后改为 26 槽直址表，消除高频分叉节点上的 popcount 排名
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): 调用点固定为 (节点, 新子节点槽位, 新子节点)
    auto convert_to_dense(Node& node, const std::uint32_t slot, const std::uint32_t child) -> void {
        const auto old_block = node.block;
        const auto new_block = children_.allocate(alphabet_size);
        std::uint32_t* const target = children_.pointer(new_block);
        for (std::uint32_t index = 0; index < alphabet_size; ++index) {
            target[index] = no_child;
        }
        const std::uint32_t* const source = children_.pointer(old_block);
        std::uint32_t pending = node.bitmap & letter_mask;
        std::uint32_t rank = 0;
        while (pending != 0) {
            const auto existing_slot = static_cast<std::uint32_t>(std::countr_zero(pending));
            pending &= pending - 1U;
            target[existing_slot] = source[rank];
            ++rank;
        }
        target[slot] = child;
        node.block = new_block;
    }

    // 在既有边内 matched 处切开：branch 接替 parent 的对应槽位，旧子节点降为 branch 的子节点
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): 调用点固定为 (父节点, 槽位, 旧子节点, 匹配长度)
    auto split_edge(const std::uint32_t parent, const std::uint32_t slot, const std::uint32_t child,
        const std::uint32_t matched) -> std::uint32_t {
        const auto old_offset = nodes_[child].label_offset;
        const auto old_length = nodes_[child].label_length;
        const auto branch = create_node(old_offset, matched, false);

        const auto suffix_offset = old_offset + matched;
        nodes_[child].label_offset = suffix_offset;
        nodes_[child].label_length = old_length - matched;
        const auto old_slot = static_cast<std::uint32_t>(chars_.at(suffix_offset) - 'a');
        attach_child(branch, old_slot, child);

        const Node& parent_node = nodes_[parent];
        const std::uint32_t flag = std::uint32_t{1} << slot;
        const auto parent_position = (parent_node.bitmap & dense_bit) != 0
            ? slot
            : static_cast<std::uint32_t>(std::popcount(parent_node.bitmap & (flag - 1U)));
        children_.at(parent_node.block + parent_position) = branch;
        return branch;
    }

    [[nodiscard]] auto child_at(const Node& node, const char letter) const -> std::uint32_t {
        const auto slot = static_cast<std::uint32_t>(letter - 'a');
        const std::uint32_t flag = std::uint32_t{1} << slot;
        if ((node.bitmap & flag) == 0) {
            return no_child;
        }
        if ((node.bitmap & dense_bit) != 0) {
            return children_.at(node.block + slot);
        }

        const auto rank = static_cast<std::uint32_t>(std::popcount(node.bitmap & (flag - 1U)));
        return children_.at(node.block + rank);
    }

    [[nodiscard]] auto matches_from(const std::uint32_t node_index, const char* cursor,
        const std::size_t remaining, const std::ptrdiff_t direction) const -> bool {
        const Node& node = nodes_[node_index];
        if (remaining == 0) {
            return (node.bitmap & terminal_bit) != 0;
        }

        const char token = *cursor;
        if (token != wildcard) {
            const auto child = child_at(node, token);
            return child != no_child && match_edge(child, cursor, remaining, direction);
        }

        std::uint32_t pending = node.bitmap & letter_mask;
        if (pending == 0) {
            return false;
        }
        const std::uint32_t* const entries = children_.pointer(node.block);
        if ((node.bitmap & dense_bit) != 0) {
            while (pending != 0) {
                const auto slot = static_cast<std::uint32_t>(std::countr_zero(pending));
                pending &= pending - 1U;
                if (match_edge(entries[slot], cursor, remaining, direction)) {
                    return true;
                }
            }
            return false;
        }
        std::uint32_t rank = 0;
        while (pending != 0) {
            pending &= pending - 1U;
            if (match_edge(entries[rank], cursor, remaining, direction)) {
                return true;
            }
            ++rank;
        }

        return false;
    }

    [[nodiscard]] auto match_edge(const std::uint32_t child, const char* cursor,
        const std::size_t remaining, const std::ptrdiff_t direction) const -> bool {
        const Node& node = nodes_[child];
        const auto label_length = node.label_length;
        if (label_length > remaining) {
            return false;
        }
        const char* const edge = chars_.pointer(node.label_offset);
        if (direction > 0) {
            for (std::uint32_t step = 0; step < label_length; ++step) {
                const char token = cursor[step];
                if (token != wildcard && token != edge[step]) {
                    return false;
                }
            }
        } else {
            for (std::uint32_t step = 0; step < label_length; ++step) {
                const char token = cursor[-static_cast<std::ptrdiff_t>(step)];
                if (token != wildcard && token != edge[step]) {
                    return false;
                }
            }
        }
        if (label_length == remaining) {
            return (node.bitmap & terminal_bit) != 0;
        }

        return matches_from(child, cursor + (direction * static_cast<std::ptrdiff_t>(label_length)),
            remaining - label_length, direction);
    }

    RadixNodePool nodes_;
    ChildPool children_;
    CharArena chars_;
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
        const auto first_wildcard = pattern.find(wildcard);
        if (first_wildcard == std::string_view::npos) {
            return forward_trie_.contains(pattern);
        }

        const auto leading = static_cast<std::size_t>(first_wildcard);
        const auto last_wildcard = pattern.rfind(wildcard);
        const auto trailing = pattern.size() - 1 - static_cast<std::size_t>(last_wildcard);
        // 通配符处的分支随通配符个数指数放大：正向要沿尾段逐个验证候选，反向要沿首段逐个验证，取固定段较短的一端展开
        if (leading < trailing) {
            return reverse_trie_.matches(pattern, true);
        }
        return forward_trie_.matches(pattern, false);
    }

private:
    RadixTrie forward_trie_;
    RadixTrie reverse_trie_;
};
