#include <cstddef>
#include <map>
#include <string>
#include <vector>

class Solution {
public:
    auto subdomainVisits(std::vector<std::string>& cpdomains) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::map<std::string, int> visit_counts;
        for (const std::string& entry : cpdomains) {
            const std::size_t separator = entry.find(' ');
            const int visits = std::stoi(entry.substr(0, separator));
            const std::string domain = entry.substr(separator + 1);

            std::size_t start = 0;
            while (true) {
                visit_counts[domain.substr(start)] += visits;
                const std::size_t dot = domain.find('.', start);
                if (dot == std::string::npos) {
                    break;
                }
                start = dot + 1;
            }
        }

        std::vector<std::string> result;
        result.reserve(visit_counts.size());
        for (const auto& [domain, visits] : visit_counts) {
            result.push_back(std::to_string(visits) + " " + domain);
        }

        return result;
    }
};
