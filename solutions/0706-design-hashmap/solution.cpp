#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace {

using Entry = std::pair<int, int>;
using Bucket = std::vector<Entry>;

auto find_entry(Bucket& bucket, int key) -> Bucket::iterator {
    return std::ranges::find_if(bucket, [key](const Entry& entry) -> bool {
        return entry.first == key;
    });
}

auto find_entry(const Bucket& bucket, int key) -> Bucket::const_iterator {
    return std::ranges::find_if(bucket, [key](const Entry& entry) -> bool {
        return entry.first == key;
    });
}

}  // namespace

class MyHashMap {
public:
    MyHashMap() : buckets_(bucket_count) {}

    void put(int key, int value) {
        Bucket& bucket = bucket_for(key);
        const auto match = find_entry(bucket, key);
        if (match != bucket.end()) {
            match->second = value;
            return;
        }

        bucket.emplace_back(key, value);
    }

    [[nodiscard]] auto get(int key) const -> int {
        const Bucket& bucket = bucket_for(key);
        const auto match = find_entry(bucket, key);
        if (match == bucket.end()) {
            return -1;
        }

        return match->second;
    }

    void remove(int key) {
        Bucket& bucket = bucket_for(key);
        const auto match = find_entry(bucket, key);
        if (match != bucket.end()) {
            bucket.erase(match);
        }
    }

private:
    static constexpr std::size_t bucket_count = 769;

    [[nodiscard]] auto bucket_for(int key) -> Bucket& {
        return buckets_[static_cast<std::size_t>(key) % bucket_count];
    }

    [[nodiscard]] auto bucket_for(int key) const -> const Bucket& {
        return buckets_[static_cast<std::size_t>(key) % bucket_count];
    }

    std::vector<Bucket> buckets_;
};
