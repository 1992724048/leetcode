#include <cstddef>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {
struct LogEntry {
    int function_id;
    int timestamp;
    bool is_start;
};

auto parse_log(const std::string& log) -> LogEntry {
    std::istringstream stream(log);
    std::string id_text;
    std::string action;
    std::string time_text;
    std::getline(stream, id_text, ':');
    std::getline(stream, action, ':');
    std::getline(stream, time_text);

    return LogEntry{.function_id = std::stoi(id_text), .timestamp = std::stoi(time_text), .is_start = action == "start"};
}
}  // namespace

class Solution {
public:
    auto exclusiveTime(int n, std::vector<std::string>& logs) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> exclusive_times(static_cast<std::size_t>(n), 0);
        std::vector<int> call_stack;
        int current_time = 0;

        for (const std::string& log : logs) {
            const LogEntry entry = parse_log(log);
            if (entry.is_start) {
                if (!call_stack.empty()) {
                    exclusive_times.at(static_cast<std::size_t>(call_stack.back())) += entry.timestamp - current_time;
                }
                call_stack.push_back(entry.function_id);
                current_time = entry.timestamp;
            } else {
                exclusive_times.at(static_cast<std::size_t>(entry.function_id)) += entry.timestamp - current_time + 1;
                call_stack.pop_back();
                current_time = entry.timestamp + 1;
            }
        }

        return exclusive_times;
    }
};
