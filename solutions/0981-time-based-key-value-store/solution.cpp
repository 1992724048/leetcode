#include <algorithm>
#include <functional>
#include <iterator>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class TimeMap {
public:
    TimeMap() = default;

    void set(std::string key, std::string value, int timestamp) {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value key parameter
        store_[key].emplace_back(timestamp, std::move(value));
    }

    auto get(const std::string& key, int timestamp) -> std::string {
        const auto found = store_.find(key);
        if (found == store_.end()) {
            return "";
        }

        const auto& entries = found->second;
        const auto position = std::ranges::upper_bound(entries, timestamp, std::less<>(), &std::pair<int, std::string>::first);
        if (position == entries.begin()) {
            return "";
        }

        return std::prev(position)->second;
    }

private:
    std::unordered_map<std::string, std::vector<std::pair<int, std::string>>> store_;
};
