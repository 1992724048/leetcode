#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace {

constexpr std::size_t kMaxOptimizedWordLength = 30;
constexpr std::size_t kMaxOptimizedTotalLength = 100000;
constexpr std::size_t kMaxOptimizedWordCount = 10000;
constexpr std::uint32_t kLetterCount = 26;
constexpr std::uint32_t kBucketCount = kLetterCount + 1;
constexpr std::uint32_t kNodeIndexBits = 17;  // 节点数上限 1 + 100000 需要 17 位
constexpr std::uint64_t kLetterMask = (1ULL << kLetterCount) - 1U;
constexpr std::uint64_t kNodeIndexMask = (1ULL << kNodeIndexBits) - 1U;
constexpr std::uint64_t kFirstChildMask = kNodeIndexMask << kLetterCount;
constexpr std::uint32_t kFailureShift = kLetterCount + kNodeIndexBits;
constexpr std::uint32_t kMetaLengthShift = 16;
constexpr std::uint32_t kMetaWordIndexMask = 0xFFFFU;

struct BuildGroup {
    std::uint32_t begin;
    std::uint32_t end;
    std::uint32_t node;
};

// meta / terminal_info 统一编码：word_index 占低 16 位，length 占高 16 位；terminal_info 为 0 表示非终态节点
struct Chain {
    const char* data;
    std::uint32_t meta;
    std::uint32_t node;
};

// links 位布局：children_mask 占 [0, 26)，first_child 占 [26, 43)，failure 占 [43, 60)
struct TrieBuild {
    std::uint64_t* links;
    std::uint32_t* outputs;
    std::uint32_t* histories;
    std::uint32_t* terminal_info;
    std::uint8_t* matched;
    std::uint32_t node_count;
};

// 层序构建工作区：entry_*/scratch_* 与 level_groups/next_groups 为两组按层交换的双缓冲；
// 每层先把上一层的单词链推进一层，再对多词组做 27 桶划分，单元素桶直接转为链。
struct BuildWorkspace {
    std::uint64_t* links;
    std::uint32_t* outputs;
    std::uint32_t* terminal_info;
    const char** entry_data;
    const char** scratch_data;
    std::uint32_t* entry_meta;
    std::uint32_t* scratch_meta;
    BuildGroup* level_groups;
    BuildGroup* next_groups;
    Chain* chains;
    std::uint8_t* buckets;
    std::uint32_t node_count;
    std::uint32_t next_count;
    std::uint32_t chain_count;
    std::uint32_t dst_offset;
    bool duplicate;
};

// NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): 临时缓冲以 unique_ptr<T[]> 持有定长连续数组并跳过值初始化
struct ScratchArena {
    std::unique_ptr<std::uint64_t[]> links;
    std::unique_ptr<std::uint32_t[]> outputs;
    std::unique_ptr<std::uint32_t[]> histories;
    std::unique_ptr<std::uint32_t[]> terminal_info;
    std::unique_ptr<const char*[]> entry_data;
    std::unique_ptr<std::uint32_t[]> entry_meta;
    std::unique_ptr<BuildGroup[]> groups;
    std::unique_ptr<Chain[]> chains;
    std::unique_ptr<std::uint8_t[]> buckets;
    std::unique_ptr<std::uint8_t[]> matched;
    std::size_t node_capacity = 0;
    std::size_t slot_capacity = 0;
};
// NOLINTEND(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)

// 线程本地临时缓冲：各数组每次使用前都会按序写入再读取，跨调用只保留容量、不保留语义状态
auto scratch_arena() -> ScratchArena& {
    thread_local ScratchArena arena;
    return arena;
}

auto reserve_scratch(ScratchArena& arena, std::size_t max_nodes, std::size_t word_slots) -> void {  // NOLINT(bugprone-easily-swappable-parameters): 调用点固定按 (节点数上限, 词槽位上限) 传参，语义不同
    if (arena.node_capacity < max_nodes) {
        // NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): 定长连续缓冲一次分配并跳过值初始化（std::vector 会清零全部容量）
        arena.links = std::make_unique_for_overwrite<std::uint64_t[]>(max_nodes);
        arena.outputs = std::make_unique_for_overwrite<std::uint32_t[]>(max_nodes);
        arena.histories = std::make_unique_for_overwrite<std::uint32_t[]>(max_nodes);
        arena.terminal_info = std::make_unique_for_overwrite<std::uint32_t[]>(max_nodes);
        // NOLINTEND(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
        arena.node_capacity = max_nodes;
    }
    if (arena.slot_capacity < word_slots) {
        // NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): 同上，按词槽位上限分配并跳过值初始化
        arena.entry_data = std::make_unique_for_overwrite<const char*[]>(2 * word_slots);
        arena.entry_meta = std::make_unique_for_overwrite<std::uint32_t[]>(2 * word_slots);
        arena.groups = std::make_unique_for_overwrite<BuildGroup[]>(2 * word_slots);
        arena.chains = std::make_unique_for_overwrite<Chain[]>(word_slots);
        arena.buckets = std::make_unique_for_overwrite<std::uint8_t[]>(word_slots);
        arena.matched = std::make_unique_for_overwrite<std::uint8_t[]>(word_slots);
        // NOLINTEND(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
        arena.slot_capacity = word_slots;
    }
}

auto advance_chains(BuildWorkspace& workspace, std::uint32_t depth) -> void {
    std::uint32_t kept = 0;
    const std::uint32_t active = workspace.chain_count;
    for (std::uint32_t index = 0; index < active; ++index) {
        Chain& chain = workspace.chains[index];
        const std::uint32_t length = chain.meta >> kMetaLengthShift;
        const std::uint32_t child = workspace.node_count;
        ++workspace.node_count;
        const std::uint64_t letter_bit = 1ULL << static_cast<std::uint32_t>(chain.data[depth] - 'a');
        workspace.links[chain.node] = letter_bit | (static_cast<std::uint64_t>(child) << kLetterCount);
        if (depth + 1U == length) {
            workspace.links[child] = 0;
            workspace.outputs[child] = 1U << depth;
            workspace.terminal_info[child] = chain.meta;
        } else {
            workspace.outputs[child] = 0;
            workspace.terminal_info[child] = 0;
            chain.node = child;
            if (kept != index) {
                workspace.chains[kept] = chain;
            }
            ++kept;
        }
    }
    workspace.chain_count = kept;
}

auto partition_group(BuildWorkspace& workspace, const BuildGroup& group, std::uint32_t depth) -> void {
    const std::uint32_t node = group.node;
    const std::uint32_t count = group.end - group.begin;
    std::array<std::uint16_t, kBucketCount> bucket_counts{};
    auto* const counts = bucket_counts.data();
    std::uint8_t* const buckets = workspace.buckets;
    for (std::uint32_t offset = 0; offset < count; ++offset) {
        const std::uint32_t index = group.begin + offset;
        const std::uint32_t meta = workspace.entry_meta[index];
        const auto bucket = static_cast<std::uint32_t>((meta >> kMetaLengthShift) == depth ? 0 : workspace.entry_data[index][depth] - 'a' + 1);
        buckets[offset] = static_cast<std::uint8_t>(bucket);
        ++counts[bucket];
    }
    if (depth != 0 && counts[0] != 0) {
        workspace.outputs[node] |= 1U << (depth - 1U);
    }

    std::array<std::uint16_t, kBucketCount> cursor{};
    auto* const positions = cursor.data();
    std::uint32_t running = workspace.dst_offset;
    for (std::uint32_t bucket = 0; bucket < kBucketCount; ++bucket) {
        positions[bucket] = static_cast<std::uint16_t>(running);
        running += counts[bucket];
    }

    std::array<const char*, kBucketCount> single_data;
    std::array<std::uint32_t, kBucketCount> single_meta;
    auto* const single_data_ptr = single_data.data();
    auto* const single_meta_ptr = single_meta.data();
    for (std::uint32_t offset = 0; offset < count; ++offset) {
        const std::uint32_t index = group.begin + offset;
        const std::uint32_t meta = workspace.entry_meta[index];
        const auto bucket = static_cast<std::uint32_t>(buckets[offset]);
        if (bucket == 0) {
            if (workspace.terminal_info[node] != 0) {
                workspace.duplicate = true;
            }
            workspace.terminal_info[node] = meta;
        } else if (counts[bucket] == 1) {
            single_data_ptr[bucket] = workspace.entry_data[index];
            single_meta_ptr[bucket] = meta;
        } else {
            workspace.scratch_data[positions[bucket]] = workspace.entry_data[index];
            workspace.scratch_meta[positions[bucket]] = meta;
        }
        ++positions[bucket];
    }

    for (std::uint32_t bucket = 1; bucket < kBucketCount; ++bucket) {
        const std::uint32_t bucket_size = counts[bucket];
        if (bucket_size == 0) {
            continue;
        }
        const std::uint32_t child = workspace.node_count;
        ++workspace.node_count;
        workspace.links[node] |= 1ULL << (bucket - 1U);
        if ((workspace.links[node] & kFirstChildMask) == 0) {
            workspace.links[node] |= static_cast<std::uint64_t>(child) << kLetterCount;
        }
        if (bucket_size == 1) {
            const std::uint32_t meta = single_meta_ptr[bucket];
            if ((meta >> kMetaLengthShift) == depth + 1U) {
                workspace.links[child] = 0;
                workspace.outputs[child] = 1U << depth;
                workspace.terminal_info[child] = meta;
            } else {
                workspace.outputs[child] = 0;
                workspace.terminal_info[child] = 0;
                workspace.chains[workspace.chain_count] = Chain{.data = single_data_ptr[bucket], .meta = meta, .node = child};
                ++workspace.chain_count;
            }
            continue;
        }
        workspace.links[child] = 0;
        workspace.outputs[child] = 0;
        workspace.terminal_info[child] = 0;
        workspace.next_groups[workspace.next_count] = BuildGroup{.begin = static_cast<std::uint32_t>(positions[bucket] - bucket_size),
                                                                 .end = static_cast<std::uint32_t>(positions[bucket]),
                                                                 .node = child,};
        ++workspace.next_count;
    }

    workspace.dst_offset = running;
}

auto build_trie(const std::vector<std::string>& words, ScratchArena& arena) -> TrieBuild {
    std::size_t total_length = 0;
    std::size_t word_count = 0;
    for (const std::string& word : words) {
        if (!word.empty()) {
            total_length += word.size();
            ++word_count;
        }
    }

    reserve_scratch(arena, total_length + 1, words.size());
    std::uint64_t* links = arena.links.get();
    std::uint32_t* outputs = arena.outputs.get();
    std::uint32_t* histories = arena.histories.get();
    std::uint32_t* terminal_info = arena.terminal_info.get();
    links[0] = 0;
    outputs[0] = 0;
    terminal_info[0] = 0;
    if (word_count == 0) {
        return TrieBuild{.links = links,
                         .outputs = outputs,
                         .histories = histories,
                         .terminal_info = terminal_info,
                         .matched = arena.matched.get(),
                         .node_count = 1,};
    }

    const char** entry_data = arena.entry_data.get();
    const char** scratch_data = entry_data + words.size();
    std::uint32_t* entry_meta = arena.entry_meta.get();
    std::uint32_t* scratch_meta = entry_meta + words.size();
    std::uint32_t entry_count = 0;
    std::uint32_t invalid = 0;
    for (std::size_t index = 0; index < words.size(); ++index) {
        const std::string& word = words[index];
        if (!word.empty()) {
            for (const char letter : word) {
                invalid |= static_cast<std::uint32_t>(letter < 'a') | static_cast<std::uint32_t>(letter > 'z');
            }
            entry_data[entry_count] = word.data();
            entry_meta[entry_count] = static_cast<std::uint32_t>(index) | (static_cast<std::uint32_t>(word.size()) << kMetaLengthShift);
            ++entry_count;
        }
    }
    if (invalid != 0) {
        return TrieBuild{.links = links,
                         .outputs = outputs,
                         .histories = histories,
                         .terminal_info = terminal_info,
                         .matched = arena.matched.get(),
                         .node_count = 0,};
    }

    BuildGroup* level_groups = arena.groups.get();
    BuildGroup* next_groups = level_groups + words.size();
    Chain* chains = arena.chains.get();

    BuildWorkspace workspace{.links = links,
                             .outputs = outputs,
                             .terminal_info = terminal_info,
                             .entry_data = entry_data,
                             .scratch_data = scratch_data,
                             .entry_meta = entry_meta,
                             .scratch_meta = scratch_meta,
                             .level_groups = level_groups,
                             .next_groups = next_groups,
                             .chains = chains,
                             .buckets = arena.buckets.get(),
                             .node_count = 1,
                             .next_count = 0,
                             .chain_count = 0,
                             .dst_offset = 0,
                             .duplicate = false,};

    std::uint32_t level_count = 0;
    std::uint32_t chain_count = 0;
    if (word_count == 1) {
        chains[0] = Chain{.data = entry_data[0], .meta = entry_meta[0], .node = 0};
        chain_count = 1;
    } else {
        level_groups[0] = BuildGroup{.begin = 0, .end = static_cast<std::uint32_t>(word_count), .node = 0};
        level_count = 1;
    }

    std::uint32_t depth = 0;
    while (level_count != 0 || chain_count != 0) {
        workspace.chain_count = chain_count;
        advance_chains(workspace, depth);

        workspace.next_count = 0;
        workspace.dst_offset = 0;
        for (std::uint32_t group_index = 0; group_index < level_count; ++group_index) {
            const BuildGroup group = workspace.level_groups[group_index];
            partition_group(workspace, group, depth);
        }
        if (workspace.duplicate) {
            return TrieBuild{.links = links,
                             .outputs = outputs,
                             .histories = histories,
                             .terminal_info = terminal_info,
                             .matched = arena.matched.get(),
                             .node_count = 0,};
        }
        std::swap(workspace.entry_data, workspace.scratch_data);
        std::swap(workspace.entry_meta, workspace.scratch_meta);
        std::swap(workspace.level_groups, workspace.next_groups);
        level_count = workspace.next_count;
        chain_count = workspace.chain_count;
        ++depth;
    }

    return TrieBuild{.links = links,
                     .outputs = outputs,
                     .histories = histories,
                     .terminal_info = terminal_info,
                     .matched = arena.matched.get(),
                     .node_count = workspace.node_count,};
}

auto resolve_matches(TrieBuild& trie, std::size_t word_slots) -> void {
    if (word_slots != 0) {
        std::memset(trie.matched, 0, word_slots);
    }
    const std::uint32_t node_count = trie.node_count;
    if (node_count < 2) {
        return;
    }

    std::uint64_t* links = trie.links;
    std::uint32_t* outputs = trie.outputs;
    std::uint32_t* histories = trie.histories;
    const std::uint32_t* terminal_info = trie.terminal_info;
    std::uint8_t* matched = trie.matched;

    std::array<std::uint32_t, kLetterCount> root_go{};
    auto* const root_go_table = root_go.data();
    const auto root_mask = static_cast<std::uint32_t>(links[0] & kLetterMask);
    const auto root_first = static_cast<std::uint32_t>((links[0] >> kLetterCount) & kNodeIndexMask);
    auto root_bits = root_mask;
    while (root_bits != 0) {
        const auto letter = static_cast<std::uint32_t>(std::countr_zero(root_bits));
        root_bits &= root_bits - 1U;
        root_go_table[letter] = root_first + static_cast<std::uint32_t>(std::popcount(root_mask & ((1U << letter) - 1U)));
    }

    histories[0] = 1;
    auto root_children = root_mask;
    auto root_child = root_first;
    while (root_children != 0) {
        root_children &= root_children - 1U;
        histories[root_child] = 1;
        ++root_child;
    }

    for (std::uint32_t index = 1; index < node_count; ++index) {
        const std::uint64_t link = links[index];
        const auto failure = static_cast<std::uint32_t>(link >> kFailureShift);
        const std::uint32_t output = outputs[index] | outputs[failure];
        outputs[index] = output;

        const std::uint32_t before = histories[index];
        const std::uint32_t after = (before << 1U) | static_cast<std::uint32_t>((output & before) != 0);

        const std::uint32_t info = terminal_info[index];
        if (info != 0) {
            const std::uint32_t self_bit = 1U << ((info >> kMetaLengthShift) - 1U);
            if ((output & before & (self_bit - 1U)) != 0) {
                matched[info & kMetaWordIndexMask] = 1;
            }
        }

        auto remaining = static_cast<std::uint32_t>(link & kLetterMask);
        auto child = static_cast<std::uint32_t>((link >> kLetterCount) & kNodeIndexMask);
        while (remaining != 0) {
            const auto letter = static_cast<std::uint32_t>(std::countr_zero(remaining));
            remaining &= remaining - 1U;
            const std::uint32_t letter_bit = 1U << letter;

            std::uint32_t state = failure;
            std::uint32_t failure_target = root_go_table[letter];
            while (state != 0) {
                const std::uint64_t state_link = links[state];
                const auto state_children = static_cast<std::uint32_t>(state_link & kLetterMask);
                if ((state_children & letter_bit) != 0) {
                    failure_target = static_cast<std::uint32_t>((state_link >> kLetterCount) & kNodeIndexMask) +
                                     static_cast<std::uint32_t>(std::popcount(state_children & (letter_bit - 1U)));
                    break;
                }
                state = static_cast<std::uint32_t>(state_link >> kFailureShift);
            }

            links[child] |= static_cast<std::uint64_t>(failure_target) << kFailureShift;
            histories[child] = after;
            ++child;
        }
    }
}

auto find_concatenated_generic(const std::vector<std::string>& words) -> std::vector<std::string>;

auto find_concatenated_optimized(const std::vector<std::string>& words) -> std::vector<std::string> {
    TrieBuild trie = build_trie(words, scratch_arena());
    if (trie.node_count == 0) {
        return find_concatenated_generic(words);
    }
    resolve_matches(trie, words.size());

    const std::uint8_t* matched = trie.matched;
    std::size_t matched_count = 0;
    for (std::size_t index = 0; index < words.size(); ++index) {
        matched_count += matched[index];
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
    if (words.size() > kMaxOptimizedWordCount) {
        return false;
    }

    std::size_t total_length = 0;
    for (const std::string& word : words) {
        if (word.size() > kMaxOptimizedWordLength) {
            return false;
        }
        total_length += word.size();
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
