#include <cstddef>
#include <span>
#include <string>
#include <vector>

namespace {

auto build_left_justified_line(const std::span<const std::string> line_words, const int max_width) -> std::string {
    std::string line;

    for (std::size_t index = 0; index < line_words.size(); ++index) {
        if (index > 0) {
            line.push_back(' ');
        }

        line += line_words[index];
    }

    line.append(static_cast<std::size_t>(max_width) - line.size(), ' ');
    return line;
}

auto build_full_justified_line(const std::span<const std::string> line_words, const int max_width) -> std::string {
    std::size_t total_word_chars = 0;
    for (const std::string& word : line_words) {
        total_word_chars += word.size();
    }

    const std::size_t gap_count = line_words.size() - 1;
    const std::size_t total_spaces = static_cast<std::size_t>(max_width) - total_word_chars;
    const std::size_t base_gap_spaces = total_spaces / gap_count;
    const std::size_t wider_gap_count = total_spaces % gap_count;

    std::string line;
    for (std::size_t index = 0; index < line_words.size(); ++index) {
        if (index > 0) {
            const std::size_t gap_index = index - 1;
            const std::size_t gap_spaces = base_gap_spaces + (gap_index < wider_gap_count ? 1 : 0);
            line.append(gap_spaces, ' ');
        }

        line += line_words[index];
    }

    return line;
}

}  // namespace

class Solution {
public:
    auto fullJustify(std::vector<std::string>& words, int max_width) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t word_count = words.size();
        const auto allowed_width = static_cast<std::size_t>(max_width);

        std::vector<std::string> lines;
        std::size_t line_begin = 0;

        while (line_begin < word_count) {
            std::size_t line_end = line_begin;
            std::size_t line_chars = 0;

            while (line_end < word_count) {
                const std::size_t gap_chars = line_end > line_begin ? 1 : 0;
                const std::size_t candidate_chars = line_chars + gap_chars + words.at(line_end).size();
                if (candidate_chars > allowed_width) {
                    break;
                }

                line_chars = candidate_chars;
                ++line_end;
            }

            const std::span<const std::string> line_words =
                std::span<const std::string>(words).subspan(line_begin, line_end - line_begin);
            const bool is_last_line = line_end == word_count;

            if (is_last_line || line_words.size() == 1) {
                lines.push_back(build_left_justified_line(line_words, max_width));
            } else {
                lines.push_back(build_full_justified_line(line_words, max_width));
            }

            line_begin = line_end;
        }

        return lines;
    }
};
