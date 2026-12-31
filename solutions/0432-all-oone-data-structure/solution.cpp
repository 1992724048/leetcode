#include <iterator>
#include <list>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>

class AllOne {
private:
    struct Bucket {
        int count;
        std::unordered_set<std::string> keys;

        explicit Bucket(int value) : count(value) {}
    };

public:
    AllOne() = default;

    auto inc(std::string key) -> void {
        const auto existing = key_buckets_.find(key);
        if (existing == key_buckets_.end()) {
            auto target = buckets_.begin();
            if (target == buckets_.end() || target->count != 1) {
                target = buckets_.emplace(buckets_.begin(), 1);
            }

            target->keys.insert(key);
            key_buckets_.emplace(std::move(key), target);
            return;
        }

        auto current = existing->second;
        auto target = std::next(current);
        if (target == buckets_.end() || target->count != current->count + 1) {
            target = buckets_.emplace(target, current->count + 1);
        }

        target->keys.insert(key);
        existing->second = target;
        current->keys.erase(key);
        if (current->keys.empty()) {
            buckets_.erase(current);
        }
    }

    auto dec(std::string key) -> void {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value string parameter
        const auto existing = key_buckets_.find(key);
        auto current = existing->second;

        if (current->count == 1) {
            current->keys.erase(key);
            key_buckets_.erase(existing);
            if (current->keys.empty()) {
                buckets_.erase(current);
            }
            return;
        }

        auto target = buckets_.end();
        if (current != buckets_.begin()) {
            target = std::prev(current);
        }
        if (target == buckets_.end() || target->count != current->count - 1) {
            target = buckets_.emplace(current, current->count - 1);
        }

        target->keys.insert(key);
        existing->second = target;
        current->keys.erase(key);
        if (current->keys.empty()) {
            buckets_.erase(current);
        }
    }

    auto getMaxKey() -> std::string {
        if (buckets_.empty()) {
            return "";
        }

        return *buckets_.back().keys.begin();
    }

    auto getMinKey() -> std::string {
        if (buckets_.empty()) {
            return "";
        }

        return *buckets_.front().keys.begin();
    }

private:
    std::list<Bucket> buckets_;
    std::unordered_map<std::string, std::list<Bucket>::iterator> key_buckets_;
};
