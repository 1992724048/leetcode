#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto isIsomorphic(std::string source, std::string target) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with by-value parameters in this order
        constexpr int unmapped = -1;
        constexpr std::size_t alphabet_size = 256;

        std::array<int, alphabet_size> forward_mapping{};
        std::array<int, alphabet_size> backward_mapping{};
        forward_mapping.fill(unmapped);
        backward_mapping.fill(unmapped);

        for (std::size_t index = 0; index < source.size(); ++index) {
            const int source_symbol = static_cast<unsigned char>(source[index]);
            const int target_symbol = static_cast<unsigned char>(target[index]);
            const auto source_slot = static_cast<std::size_t>(source_symbol);
            const auto target_slot = static_cast<std::size_t>(target_symbol);
            const int mapped_target = forward_mapping.at(source_slot);

            if (mapped_target == unmapped && backward_mapping.at(target_slot) == unmapped) {
                forward_mapping.at(source_slot) = target_symbol;
                backward_mapping.at(target_slot) = source_symbol;
                continue;
            }

            if (mapped_target != target_symbol || backward_mapping.at(target_slot) != source_symbol) {
                return false;
            }
        }

        return true;
    }
};
