#include <string>
#include <unordered_map>

class MapSum {
public:
    MapSum() = default;

    auto insert(const std::string& key, int val) -> void {
        values_[key] = val;
    }

    auto sum(const std::string& prefix) -> int {
        int total = 0;
        for (const auto& [key, value] : values_) {
            if (key.starts_with(prefix)) {
                total += value;
            }
        }

        return total;
    }

private:
    std::unordered_map<std::string, int> values_;
};
