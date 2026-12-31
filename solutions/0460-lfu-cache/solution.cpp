#include <cstddef>
#include <list>
#include <unordered_map>

class LFUCache {
private:
    struct Node {
        int value;
        int frequency;
        std::list<int>::iterator position;
    };

public:
    explicit LFUCache(int capacity) : capacity_(capacity) {}

    auto get(int key) -> int {
        const auto entry = nodes_.find(key);
        if (entry == nodes_.end()) {
            return -1;
        }

        touch(entry);
        return entry->second.value;
    }

    auto put(int key, int value) -> void {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (key, value) parameter order
        if (capacity_ <= 0) {
            return;
        }

        const auto entry = nodes_.find(key);
        if (entry != nodes_.end()) {
            entry->second.value = value;
            touch(entry);
            return;
        }

        if (nodes_.size() == static_cast<std::size_t>(capacity_)) {
            const auto victim_bucket = buckets_.find(min_frequency_);
            const int victim_key = victim_bucket->second.back();
            victim_bucket->second.pop_back();
            if (victim_bucket->second.empty()) {
                buckets_.erase(victim_bucket);
            }
            nodes_.erase(victim_key);
        }

        std::list<int>& target = buckets_[1];
        target.push_front(key);
        nodes_.emplace(key, Node{.value = value, .frequency = 1, .position = target.begin()});
        min_frequency_ = 1;
    }

private:
    auto touch(std::unordered_map<int, Node>::iterator entry) -> void {
        const int key = entry->first;
        const int frequency = entry->second.frequency;

        std::list<int>& current = buckets_.at(frequency);
        current.erase(entry->second.position);
        if (current.empty()) {
            buckets_.erase(frequency);
            if (min_frequency_ == frequency) {
                min_frequency_ = frequency + 1;
            }
        }

        std::list<int>& next = buckets_[frequency + 1];
        next.push_front(key);
        entry->second.frequency = frequency + 1;
        entry->second.position = next.begin();
    }

    int capacity_;
    int min_frequency_ = 0;
    std::unordered_map<int, Node> nodes_;
    std::unordered_map<int, std::list<int>> buckets_;
};
