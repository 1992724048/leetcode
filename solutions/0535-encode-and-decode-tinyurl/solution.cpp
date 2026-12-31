#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

class Solution {
public:
    auto encode(std::string long_url) -> std::string {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value parameter
        const std::string short_url = std::string(short_prefix) + std::to_string(next_id_);
        ++next_id_;
        url_table_.emplace(short_url, std::move(long_url));

        return short_url;
    }

    auto decode(std::string short_url) -> std::string {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value parameter
        return url_table_.at(short_url);
    }

private:
    static constexpr std::string_view short_prefix = "http://tinyurl.com/";

    std::unordered_map<std::string, std::string> url_table_;
    int next_id_ = 0;
};
