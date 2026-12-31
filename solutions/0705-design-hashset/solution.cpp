#include <algorithm>
#include <cstddef>
#include <vector>

class MyHashSet {
public:
    MyHashSet() : buckets_(bucket_count) {}

    void add(int key) {
        std::vector<int>& bucket = bucket_for(key);
        if (std::ranges::find(bucket, key) == bucket.end()) {
            bucket.push_back(key);
        }
    }

    void remove(int key) {
        std::vector<int>& bucket = bucket_for(key);
        const auto match = std::ranges::find(bucket, key);
        if (match != bucket.end()) {
            bucket.erase(match);
        }
    }

    [[nodiscard]] auto contains(int key) const -> bool {
        const std::vector<int>& bucket = bucket_for(key);
        return std::ranges::find(bucket, key) != bucket.end();
    }

private:
    static constexpr std::size_t bucket_count = 769;

    [[nodiscard]] auto bucket_for(int key) -> std::vector<int>& {
        return buckets_[static_cast<std::size_t>(key) % bucket_count];
    }

    [[nodiscard]] auto bucket_for(int key) const -> const std::vector<int>& {
        return buckets_[static_cast<std::size_t>(key) % bucket_count];
    }

    std::vector<std::vector<int>> buckets_;
};
