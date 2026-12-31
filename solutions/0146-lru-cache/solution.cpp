#include <cstddef>
#include <list>
#include <unordered_map>
#include <utility>

class LRUCache {
private:
    using CacheEntry = std::pair<int, int>;
    using RecencyList = std::list<CacheEntry>;
    using EntryIndex = std::unordered_map<int, RecencyList::iterator>;

    static constexpr int missing_value = -1;

public:
    explicit LRUCache(int capacity) : capacity_(capacity) {}

    auto get(int key) -> int {
        const auto entry = entries_.find(key);
        if (entry == entries_.end()) {
            return missing_value;
        }

        order_.splice(order_.begin(), order_, entry->second);
        return entry->second->second;
    }

    auto put(int key, int value) -> void {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (key, value) parameter order
        const auto entry = entries_.find(key);
        if (entry != entries_.end()) {
            entry->second->second = value;
            order_.splice(order_.begin(), order_, entry->second);
            return;
        }

        if (order_.size() == static_cast<std::size_t>(capacity_)) {
            entries_.erase(order_.back().first);
            order_.pop_back();
        }

        order_.emplace_front(key, value);
        entries_.emplace(key, order_.begin());
    }

private:
    int capacity_;
    RecencyList order_;
    EntryIndex entries_;
};
