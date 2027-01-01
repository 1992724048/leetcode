#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace {

constexpr std::size_t kMaxOptimizedWordLength = 30;
constexpr std::size_t kMaxOptimizedTotalLength = 100000;
constexpr std::uint32_t kLetterCount = 26;
constexpr std::uint32_t kBucketCount = kLetterCount + 1;
constexpr std::uint32_t kNodeIndexBits = 17;  // 节点数上限 1 + 100000 需要 17 位
constexpr std::uint64_t kLetterMask = (1ULL << kLetterCount) - 1U;
constexpr std::uint64_t kNodeIndexMask = (1ULL << kNodeIndexBits) - 1U;
constexpr std::uint64_t kFirstChildMask = kNodeIndexMask << kLetterCount;
constexpr std::uint32_t kFailureShift = kLetterCount + kNodeIndexBits;

struct NodeState {
    std::uint32_t output_mask;
    std::uint32_t history;
};

struct BuildGroup {
    std::uint32_t begin;
    std::uint32_t end;
    std::uint32_t node;
};

struct WordEntry {
    const char* data;
    std::uint32_t word_index;
    std::uint8_t length;
};

struct TerminalWord {
    std::uint32_t node;
    std::uint32_t word_index;
    std::uint32_t length;
};

// links 位布局：children_mask 占 [0, 26)，first_child 占 [26, 43)，failure 占 [43, 60)
// NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): 按上限一次分配连续缓冲并跳过值初始化（std::vector 会清零全部容量）
struct TrieBuild {
    std::unique_ptr<std::uint64_t[]> links;
    std::unique_ptr<NodeState[]> states;
    std::uint32_t node_count = 0;
    std::unique_ptr<TerminalWord[]> terminals;
    std::uint32_t terminal_count = 0;
};
// NOLINTEND(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)

struct BuildWorkspace {
    std::uint64_t* links;
    NodeState* states;
    TerminalWord* terminals;
    WordEntry* entries;
    WordEntry* scratch;
    BuildGroup* level_groups;
    BuildGroup* next_groups;
    std::uint32_t node_count;
    std::uint32_t terminal_count;
    std::uint32_t next_count;
    std::uint32_t dst_offset;
};

auto advance_state(const std::uint64_t* links, std::uint32_t state, char letter) -> std::uint32_t {  // NOLINT(bugprone-easily-swappable-parameters): 调用点固定按 (state, letter) 传参，节点号与字符语义不同
    const std::uint32_t letter_bit = 1U << (static_cast<std::uint32_t>(letter - 'a') & 31U);
    while (true) {
        const std::uint64_t link = links[state];
        const auto children_mask = static_cast<std::uint32_t>(link & kLetterMask);
        if ((children_mask & letter_bit) != 0) {
            const auto first_child = static_cast<std::uint32_t>((link >> kLetterCount) & kNodeIndexMask);
            return first_child + static_cast<std::uint32_t>(std::popcount(children_mask & (letter_bit - 1U)));
        }
        if (state == 0) {
            return 0;
        }
        state = static_cast<std::uint32_t>(link >> kFailureShift);
    }
}

auto append_single_word(BuildWorkspace& workspace, const BuildGroup& group, std::uint32_t depth) -> void {
    const WordEntry entry = workspace.entries[group.begin];
    const std::uint32_t node = group.node;
    if (depth != 0 && entry.length == depth) {
        workspace.states[node].output_mask |= 1U << (depth - 1U);
        workspace.terminals[workspace.terminal_count] = TerminalWord{.node = node, .word_index = entry.word_index, .length = depth};
        ++workspace.terminal_count;
        return;
    }

    workspace.scratch[workspace.dst_offset] = entry;
    const std::uint32_t child = workspace.node_count;
    ++workspace.node_count;
    workspace.links[child] = 0;
    workspace.states[child].output_mask = 0;
    const std::uint64_t letter_bit = 1ULL << static_cast<std::uint32_t>(entry.data[depth] - 'a');
    workspace.links[node] = letter_bit | (static_cast<std::uint64_t>(child) << kLetterCount);
    workspace.next_groups[workspace.next_count] = BuildGroup{.begin = workspace.dst_offset, .end = workspace.dst_offset + 1U, .node = child};
    ++workspace.next_count;
    ++workspace.dst_offset;
}

auto partition_group(BuildWorkspace& workspace, const BuildGroup& group, std::uint32_t depth) -> void {
    const std::uint32_t node = group.node;
    std::array<std::uint32_t, kBucketCount> bucket_counts{};
    auto* const counts = bucket_counts.data();
    for (std::uint32_t index = group.begin; index < group.end; ++index) {
        const WordEntry entry = workspace.entries[index];
        const std::uint32_t bucket = entry.length == depth ? 0U : static_cast<std::uint32_t>(entry.data[depth] - 'a') + 1U;
        ++counts[bucket];
    }
    if (depth != 0 && counts[0] != 0) {
        workspace.states[node].output_mask |= 1U << (depth - 1U);
    }

    std::array<std::uint32_t, kBucketCount> cursor{};
    auto* const positions = cursor.data();
    std::uint32_t running = workspace.dst_offset;
    for (std::uint32_t bucket = 0; bucket < kBucketCount; ++bucket) {
        positions[bucket] = running;
        running += counts[bucket];
    }

    for (std::uint32_t index = group.begin; index < group.end; ++index) {
        const WordEntry entry = workspace.entries[index];
        const std::uint32_t bucket = entry.length == depth ? 0U : static_cast<std::uint32_t>(entry.data[depth] - 'a') + 1U;
        workspace.scratch[positions[bucket]] = entry;
        if (bucket == 0) {
            workspace.terminals[workspace.terminal_count] = TerminalWord{.node = node, .word_index = entry.word_index, .length = depth};
            ++workspace.terminal_count;
        }
        ++positions[bucket];
    }

    for (std::uint32_t bucket = 1; bucket < kBucketCount; ++bucket) {
        if (counts[bucket] == 0) {
            continue;
        }
        const std::uint32_t child = workspace.node_count;
        ++workspace.node_count;
        workspace.links[child] = 0;
        workspace.states[child].output_mask = 0;
        workspace.links[node] |= 1ULL << (bucket - 1U);
        if ((workspace.links[node] & kFirstChildMask) == 0) {
            workspace.links[node] |= static_cast<std::uint64_t>(child) << kLetterCount;
        }
        workspace.next_groups[workspace.next_count] =
            BuildGroup{.begin = positions[bucket] - counts[bucket], .end = positions[bucket], .node = child};
        ++workspace.next_count;
    }

    workspace.dst_offset = running;
}

auto build_trie(const std::vector<std::string>& words) -> TrieBuild {
    TrieBuild trie;
    std::size_t total_length = 0;
    std::size_t word_count = 0;
    for (const std::string& word : words) {
        if (!word.empty()) {
            total_length += word.size();
            ++word_count;
        }
    }

    const std::size_t max_nodes = total_length + 1;
    // NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): 按节点数上限一次分配连续缓冲并跳过值初始化
    trie.links = std::make_unique_for_overwrite<std::uint64_t[]>(max_nodes);
    trie.states = std::make_unique_for_overwrite<NodeState[]>(max_nodes);
    // NOLINTEND(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
    trie.links[0] = 0;
    trie.states[0].output_mask = 0;
    if (word_count == 0) {
        trie.node_count = 1;
        return trie;
    }

    // NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): 按词数上限一次分配连续缓冲并跳过值初始化
    trie.terminals = std::make_unique_for_overwrite<TerminalWord[]>(word_count);
    std::unique_ptr<WordEntry[]> entry_storage = std::make_unique_for_overwrite<WordEntry[]>(2 * word_count);
    std::unique_ptr<BuildGroup[]> group_storage = std::make_unique_for_overwrite<BuildGroup[]>(2 * word_count);
    // NOLINTEND(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
    WordEntry* entries = entry_storage.get();
    WordEntry* scratch = entries + word_count;
    std::uint32_t entry_count = 0;
    for (std::size_t index = 0; index < words.size(); ++index) {
        const std::string& word = words[index];
        if (!word.empty()) {
            entries[entry_count] = WordEntry{.data = word.data(), .word_index = static_cast<std::uint32_t>(index), .length = static_cast<std::uint8_t>(word.size())};
            ++entry_count;
        }
    }

    BuildGroup* level_groups = group_storage.get();
    BuildGroup* next_groups = level_groups + word_count;
    level_groups[0] = BuildGroup{.begin = 0, .end = static_cast<std::uint32_t>(word_count), .node = 0};

    BuildWorkspace workspace{.links = trie.links.get(),
                             .states = trie.states.get(),
                             .terminals = trie.terminals.get(),
                             .entries = entries,
                             .scratch = scratch,
                             .level_groups = level_groups,
                             .next_groups = next_groups,
                             .node_count = 1,
                             .terminal_count = 0,
                             .next_count = 0,
                             .dst_offset = 0,};

    std::uint32_t level_count = 1;
    std::uint32_t depth = 0;
    while (level_count != 0) {
        workspace.next_count = 0;
        workspace.dst_offset = 0;
        for (std::uint32_t group_index = 0; group_index < level_count; ++group_index) {
            const BuildGroup group = workspace.level_groups[group_index];
            if (group.end - group.begin == 1) {
                append_single_word(workspace, group, depth);
            } else {
                partition_group(workspace, group, depth);
            }
        }
        std::swap(workspace.entries, workspace.scratch);
        std::swap(workspace.level_groups, workspace.next_groups);
        level_count = workspace.next_count;
        ++depth;
    }

    trie.node_count = workspace.node_count;
    trie.terminal_count = workspace.terminal_count;
    return trie;
}

auto resolve_matches(TrieBuild& trie, std::size_t word_count) -> std::vector<std::uint8_t> {
    std::vector<std::uint8_t> matched(word_count, 0);
    const std::uint32_t node_count = trie.node_count;
    if (node_count < 2) {
        return matched;
    }

    std::uint64_t* links = trie.links.get();
    NodeState* states = trie.states.get();
    const TerminalWord* terminals = trie.terminals.get();
    states[0].history = 1;
    auto root_children = static_cast<std::uint32_t>(links[0] & kLetterMask);
    auto root_child = static_cast<std::uint32_t>((links[0] >> kLetterCount) & kNodeIndexMask);
    while (root_children != 0) {
        root_children &= root_children - 1U;
        states[root_child].history = 1;
        ++root_child;
    }

    std::uint32_t terminal_cursor = 0;
    const std::uint32_t terminal_count = trie.terminal_count;
    for (std::uint32_t index = 1; index < node_count; ++index) {
        const std::uint64_t link = links[index];
        const auto failure = static_cast<std::uint32_t>(link >> kFailureShift);
        const std::uint32_t output = states[index].output_mask | states[failure].output_mask;
        states[index].output_mask = output;

        const std::uint32_t before = states[index].history;
        const std::uint32_t after = (before << 1U) | static_cast<std::uint32_t>((output & before) != 0);

        if (terminal_cursor < terminal_count && terminals[terminal_cursor].node == index) {
            const TerminalWord terminal = terminals[terminal_cursor];
            const std::uint32_t self_bit = 1U << (terminal.length - 1U);
            if ((output & before & (self_bit - 1U)) != 0) {
                matched[terminal.word_index] = 1;
            }
            ++terminal_cursor;
        }

        auto remaining = static_cast<std::uint32_t>(link & kLetterMask);
        auto child = static_cast<std::uint32_t>((link >> kLetterCount) & kNodeIndexMask);
        while (remaining != 0) {
            const auto letter = static_cast<std::uint32_t>(std::countr_zero(remaining));
            remaining &= remaining - 1U;
            const std::uint32_t failure_target = advance_state(links, failure, static_cast<char>('a' + letter));
            links[child] |= static_cast<std::uint64_t>(failure_target) << kFailureShift;
            states[child].history = after;
            ++child;
        }
    }
    return matched;
}

auto find_concatenated_optimized(const std::vector<std::string>& words) -> std::vector<std::string> {
    TrieBuild trie = build_trie(words);
    const std::vector<std::uint8_t> matched = resolve_matches(trie, words.size());

    std::size_t matched_count = 0;
    for (const std::uint8_t flag : matched) {
        matched_count += flag;
    }

    std::vector<std::string> concatenated;
    concatenated.reserve(matched_count);
    for (std::size_t index = 0; index < words.size(); ++index) {
        if (matched[index] != 0) {
            concatenated.push_back(words[index]);
        }
    }
    return concatenated;
}

auto is_optimizable_input(const std::vector<std::string>& words) -> bool {
    std::size_t total_length = 0;
    for (const std::string& word : words) {
        if (word.size() > kMaxOptimizedWordLength) {
            return false;
        }
        total_length += word.size();
        for (const char letter : word) {
            if (letter < 'a' || letter > 'z') {
                return false;
            }
        }
    }
    return total_length <= kMaxOptimizedTotalLength;
}

auto can_concatenate_generic(std::string_view word, const std::unordered_set<std::string_view>& dictionary) -> bool {
    const std::size_t length = word.size();
    if (length < 2) {
        return false;
    }

    std::vector<bool> reachable(length + 1, false);
    reachable[0] = true;
    for (std::size_t end = 1; end <= length; ++end) {
        for (std::size_t begin = 0; begin < end; ++begin) {
            if (!reachable[begin] || (begin == 0 && end == length)) {
                continue;
            }
            if (dictionary.contains(word.substr(begin, end - begin))) {
                reachable[end] = true;
                break;
            }
        }
    }
    return reachable[length];
}

auto find_concatenated_generic(const std::vector<std::string>& words) -> std::vector<std::string> {
    std::unordered_set<std::string_view> dictionary;
    dictionary.reserve(words.size());
    for (const std::string& word : words) {
        dictionary.insert(word);
    }

    std::vector<std::string> concatenated;
    for (const std::string& word : words) {
        if (can_concatenate_generic(word, dictionary)) {
            concatenated.push_back(word);
        }
    }
    return concatenated;
}

}  // namespace

class Solution {
public:
    auto findAllConcatenatedWordsInADict(std::vector<std::string>& words) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (!is_optimizable_input(words)) {
            return find_concatenated_generic(words);
        }

        return find_concatenated_optimized(words);
    }
};
