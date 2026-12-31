#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

class Solution {
public:
    auto simplifyPath(std::string path) -> std::string {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::string_view current_directory = ".";
        constexpr std::string_view parent_directory = "..";
        constexpr std::string_view separator = "/";

        std::vector<std::string_view> directories;
        std::string_view remaining = path;

        while (!remaining.empty()) {
            const std::size_t slash_position = remaining.find(separator);
            const std::string_view segment = remaining.substr(0, slash_position);
            if (slash_position == std::string_view::npos) {
                remaining = {};
            } else {
                remaining.remove_prefix(slash_position + separator.size());
            }

            if (segment.empty() || segment == current_directory) {
                continue;
            }

            if (segment == parent_directory) {
                if (!directories.empty()) {
                    directories.pop_back();
                }

                continue;
            }

            directories.push_back(segment);
        }

        std::string canonical_path;
        for (const std::string_view directory : directories) {
            canonical_path.push_back('/');
            canonical_path.append(directory);
        }

        if (canonical_path.empty()) {
            return "/";
        }

        return canonical_path;
    }
};
