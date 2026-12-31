#include <cstddef>
#include <string>

namespace {

constexpr int decimal_base = 10;

}  // namespace

class Solution {
public:
    auto compareVersion(std::string version1, std::string version2) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t length1 = version1.size();
        const std::size_t length2 = version2.size();
        std::size_t index1 = 0;
        std::size_t index2 = 0;

        while (index1 < length1 || index2 < length2) {
            int revision1 = 0;
            while (index1 < length1 && version1[index1] != '.') {
                revision1 = (revision1 * decimal_base) + (version1[index1] - '0');
                ++index1;
            }

            int revision2 = 0;
            while (index2 < length2 && version2[index2] != '.') {
                revision2 = (revision2 * decimal_base) + (version2[index2] - '0');
                ++index2;
            }

            if (revision1 != revision2) {
                return revision1 < revision2 ? -1 : 1;
            }

            ++index1;
            ++index2;
        }

        return 0;
    }
};
