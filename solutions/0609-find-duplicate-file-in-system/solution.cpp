#include <cstddef>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

auto parse_section(const std::string& info) -> std::pair<std::string_view, std::string_view> {
    const std::string_view view(info);
    const std::size_t separator = view.find(' ');
    if (separator == std::string_view::npos) {
        return {view, std::string_view{}};
    }

    return {view.substr(0, separator), view.substr(separator + 1)};
}

}  // namespace

class Solution {
public:
    auto findDuplicate(std::vector<std::string>& paths) -> std::vector<std::vector<std::string>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<std::string_view, std::vector<std::string>> groups;

        for (const std::string& info : paths) {
            const auto [directory, files] = parse_section(info);
            std::string_view remaining = files;

            while (!remaining.empty()) {
                const std::size_t separator = remaining.find(' ');
                const std::string_view entry = remaining.substr(0, separator);
                const std::size_t open = entry.find('(');
                const std::size_t close = entry.rfind(')');
                if (open != std::string_view::npos && close != std::string_view::npos && open < close) {
                    const std::string_view name = entry.substr(0, open);
                    const std::string_view content = entry.substr(open + 1, close - open - 1);

                    std::string full_path(directory);
                    full_path += '/';
                    full_path += name;
                    groups[content].push_back(std::move(full_path));
                }

                if (separator == std::string_view::npos) {
                    break;
                }
                remaining.remove_prefix(separator + 1);
            }
        }

        std::vector<std::vector<std::string>> result;
        for (auto& group : groups) {
            if (group.second.size() >= 2) {
                result.push_back(std::move(group.second));
            }
        }

        return result;
    }
};
