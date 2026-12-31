#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr int decimal_base = 10;
constexpr int max_ipv4_octet = 255;
constexpr std::size_t ipv6_part_count = 8;

auto split_parts(std::string_view text, char delimiter) -> std::vector<std::string_view> {
    std::vector<std::string_view> parts;
    std::size_t start = 0;

    while (true) {
        const std::size_t position = text.find(delimiter, start);
        if (position == std::string_view::npos) {
            parts.push_back(text.substr(start));
            return parts;
        }

        parts.push_back(text.substr(start, position - start));
        start = position + 1;
    }
}

auto is_ipv4(std::string_view text) -> bool {
    const std::vector<std::string_view> parts = split_parts(text, '.');
    if (parts.size() != 4) {
        return false;
    }

    for (const std::string_view part : parts) {
        if (part.empty() || part.size() > 3) {
            return false;
        }
        if (part.size() > 1 && part.front() == '0') {
            return false;
        }

        int value = 0;
        for (const char digit : part) {
            if (digit < '0' || digit > '9') {
                return false;
            }
            value = (value * decimal_base) + (digit - '0');
        }

        if (value > max_ipv4_octet) {
            return false;
        }
    }

    return true;
}

auto is_hex_digit(char character) -> bool {
    const bool is_digit = character >= '0' && character <= '9';
    const bool is_lower = character >= 'a' && character <= 'f';
    const bool is_upper = character >= 'A' && character <= 'F';
    return is_digit || is_lower || is_upper;
}

auto is_ipv6(std::string_view text) -> bool {
    const std::vector<std::string_view> parts = split_parts(text, ':');
    if (parts.size() != ipv6_part_count) {
        return false;
    }

    for (const std::string_view part : parts) {
        if (part.empty() || part.size() > 4) {
            return false;
        }
        for (const char character : part) {
            if (!is_hex_digit(character)) {
                return false;
            }
        }
    }

    return true;
}

}  // namespace

class Solution {
public:
    auto validIPAddress(std::string query_ip) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member function with a by-value string parameter
        if (query_ip.find('.') != std::string::npos) {
            return is_ipv4(query_ip) ? "IPv4" : "Neither";
        }
        if (query_ip.find(':') != std::string::npos) {
            return is_ipv6(query_ip) ? "IPv6" : "Neither";
        }

        return "Neither";
    }
};
