#include <cctype>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Solution {
public:
    auto evaluate(std::string expression) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        tokens_.clear();
        scopes_.clear();
        tokenize(expression);
        std::size_t position = 0;
        return parse_expression(position);
    }

private:
    auto tokenize(const std::string& expression) -> void {
        std::string current;
        for (const char symbol : expression) {
            if (symbol == '(' || symbol == ')') {
                if (!current.empty()) {
                    tokens_.push_back(current);
                    current.clear();
                }
                tokens_.emplace_back(1, symbol);
            } else if (symbol == ' ') {
                if (!current.empty()) {
                    tokens_.push_back(current);
                    current.clear();
                }
            } else {
                current.push_back(symbol);
            }
        }

        if (!current.empty()) {
            tokens_.push_back(current);
        }
    }

    auto parse_expression(std::size_t& position) -> int {
        const std::string& token = tokens_[position];
        if (token.front() != '(') {
            ++position;
            return parse_atom(token);
        }

        ++position;
        const std::string operation = tokens_[position];
        ++position;

        if (operation == "let") {
            return parse_let(position);
        }

        const int left = parse_expression(position);
        const int right = parse_expression(position);
        ++position;
        return operation == "add" ? left + right : left * right;
    }

    auto parse_let(std::size_t& position) -> int {
        scopes_.emplace_back();
        while (true) {
            const std::string& token = tokens_[position];
            if (token == "(") {
                const int result = parse_expression(position);
                ++position;
                scopes_.pop_back();
                return result;
            }

            if (tokens_[position + 1] != ")") {
                const std::string name = token;
                ++position;
                const int value = parse_expression(position);
                scopes_.back()[name] = value;
                continue;
            }

            const int result = parse_atom(token);
            position += 2;
            scopes_.pop_back();
            return result;
        }
    }

    [[nodiscard]] auto parse_atom(const std::string& token) const -> int {
        const char first = token.front();
        if (first == '-' || std::isdigit(static_cast<unsigned char>(first)) != 0) {
            return std::stoi(token);
        }

        int value = 0;
        for (const auto& scope : scopes_) {
            const auto found = scope.find(token);
            if (found != scope.end()) {
                value = found->second;
            }
        }

        return value;
    }

    std::vector<std::string> tokens_;
    std::vector<std::unordered_map<std::string, int>> scopes_;
};
