#include <cstddef>
#include <vector>

namespace {

constexpr int byte_mask = 0xFF;
constexpr int continuation_mask = 0xC0;
constexpr int continuation_prefix = 0x80;
constexpr int single_byte_limit = 0x80;
constexpr int two_byte_prefix_mask = 0xE0;
constexpr int two_byte_prefix = 0xC0;
constexpr int three_byte_prefix_mask = 0xF0;
constexpr int three_byte_prefix = 0xE0;
constexpr int four_byte_prefix_mask = 0xF8;
constexpr int four_byte_prefix = 0xF0;

auto expected_continuation_bytes(const int byte) -> int {
    if ((byte & single_byte_limit) == 0) {
        return 0;
    }
    if ((byte & two_byte_prefix_mask) == two_byte_prefix) {
        return 1;
    }
    if ((byte & three_byte_prefix_mask) == three_byte_prefix) {
        return 2;
    }
    if ((byte & four_byte_prefix_mask) == four_byte_prefix) {
        return 3;
    }
    return -1;
}

}  // namespace

class Solution {
public:
    auto validUtf8(std::vector<int>& data) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        std::size_t index = 0;

        while (index < data.size()) {
            const int continuation_count = expected_continuation_bytes(data.at(index) & byte_mask);
            if (continuation_count < 0 || index + static_cast<std::size_t>(continuation_count) >= data.size()) {
                return false;
            }

            for (int offset = 1; offset <= continuation_count; ++offset) {
                const int next_byte = data.at(index + static_cast<std::size_t>(offset));
                if ((next_byte & continuation_mask) != continuation_prefix) {
                    return false;
                }
            }

            index += 1 + static_cast<std::size_t>(continuation_count);
        }

        return true;
    }
};
