#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto findCircleNum(std::vector<std::vector<int>>& is_connected) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int city_count = static_cast<int>(is_connected.size());
        std::vector<std::uint8_t> visited(static_cast<std::size_t>(city_count), 0);
        int provinces = 0;

        for (int start = 0; start < city_count; ++start) {
            const auto start_index = static_cast<std::size_t>(start);
            if (visited.at(start_index) != 0) {
                continue;
            }

            ++provinces;
            visited.at(start_index) = 1;
            std::vector<int> stack{start};

            while (!stack.empty()) {
                const int city = stack.back();
                stack.pop_back();
                const auto& links = is_connected.at(static_cast<std::size_t>(city));

                for (int next = 0; next < city_count; ++next) {
                    const auto next_index = static_cast<std::size_t>(next);
                    const bool is_linked = links.at(next_index) == 1;
                    if (is_linked && visited.at(next_index) == 0) {
                        visited.at(next_index) = 1;
                        stack.push_back(next);
                    }
                }
            }
        }

        return provinces;
    }
};
