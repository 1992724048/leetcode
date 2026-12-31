#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr std::size_t min_tag_name_length = 1;
constexpr std::size_t max_tag_name_length = 9;
constexpr std::string_view cdata_prefix = "<![CDATA[";
constexpr std::string_view cdata_suffix = "]]>";

auto is_valid_tag_name(const std::string_view name) -> bool {
    if (name.size() < min_tag_name_length || name.size() > max_tag_name_length) {
        return false;
    }

    return std::ranges::all_of(name, [](const char letter) -> bool { return letter >= 'A' && letter <= 'Z'; });
}

class TagParser {
public:
    explicit TagParser(const std::string_view text) : text_(text) {}

    auto is_valid() -> bool {
        while (position_ < text_.size()) {
            if (text_[position_] != '<') {
                if (!consume_plain_character()) {
                    return false;
                }
                continue;
            }

            if (text_.substr(position_).starts_with(cdata_prefix)) {
                if (!consume_cdata()) {
                    return false;
                }
                continue;
            }

            if (!consume_tag()) {
                return false;
            }

            if (open_tags_.empty() && position_ != text_.size()) {
                return false;
            }
        }

        return has_outer_tag_ && open_tags_.empty();
    }

private:
    auto consume_plain_character() -> bool {
        if (open_tags_.empty()) {
            return false;
        }

        ++position_;
        return true;
    }

    auto consume_cdata() -> bool {
        if (open_tags_.empty()) {
            return false;
        }

        const std::size_t cdata_end = text_.find(cdata_suffix, position_ + cdata_prefix.size());
        if (cdata_end == std::string_view::npos) {
            return false;
        }

        position_ = cdata_end + cdata_suffix.size();
        return true;
    }

    auto consume_tag() -> bool {
        const std::size_t tag_end = text_.find('>', position_ + 1);
        if (tag_end == std::string_view::npos) {
            return false;
        }

        const bool is_end_tag = text_[position_ + 1] == '/';
        const std::size_t name_begin = position_ + (is_end_tag ? 2 : 1);
        const std::string_view name = text_.substr(name_begin, tag_end - name_begin);
        return is_end_tag ? close_tag(name, tag_end) : open_tag(name, tag_end);
    }

    auto open_tag(const std::string_view name, const std::size_t tag_end) -> bool {
        if (!is_valid_tag_name(name)) {
            return false;
        }

        open_tags_.push_back(name);
        has_outer_tag_ = true;
        position_ = tag_end + 1;
        return true;
    }

    auto close_tag(const std::string_view name, const std::size_t tag_end) -> bool {
        if (open_tags_.empty() || open_tags_.back() != name) {
            return false;
        }

        open_tags_.pop_back();
        position_ = tag_end + 1;
        return true;
    }

    std::string_view text_;
    std::vector<std::string_view> open_tags_;
    std::size_t position_ = 0;
    bool has_outer_tag_ = false;
};

}  // namespace

class Solution {
public:
    auto isValid(std::string code) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        TagParser parser(code);
        return parser.is_valid();
    }
};
