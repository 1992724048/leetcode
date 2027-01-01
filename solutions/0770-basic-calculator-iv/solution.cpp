#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iterator>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using Polynomial = std::map<std::string, long long>;

auto split_term(const std::string_view term) -> std::vector<std::string> {
    std::vector<std::string> variables;
    std::size_t start = 0;
    while (start < term.size()) {
        const std::size_t separator = term.find('*', start);
        if (separator == std::string_view::npos) {
            variables.emplace_back(term.substr(start));
            break;
        }
        variables.emplace_back(term.substr(start, separator - start));
        start = separator + 1;
    }
    return variables;
}

auto multiply_terms(const std::string_view left, const std::string_view right) -> std::string {
    if (left.empty()) {
        return std::string(right);
    }
    if (right.empty()) {
        return std::string(left);
    }

    std::vector<std::string> left_variables = split_term(left);
    std::vector<std::string> right_variables = split_term(right);
    std::vector<std::string> merged;
    merged.reserve(left_variables.size() + right_variables.size());
    std::ranges::merge(left_variables, right_variables, std::back_inserter(merged));

    std::string key;
    for (std::size_t index = 0; index < merged.size(); ++index) {
        if (index > 0) {
            key.push_back('*');
        }
        key += merged[index];
    }
    return key;
}

auto multiply_polynomials(const Polynomial& left, const Polynomial& right) -> Polynomial {  // NOLINT(bugprone-easily-swappable-parameters): 多项式乘法可交换，左右参数互换结果相同
    Polynomial product;
    for (const auto& [left_term, left_coefficient] : left) {
        for (const auto& [right_term, right_coefficient] : right) {
            product[multiply_terms(left_term, right_term)] += left_coefficient * right_coefficient;
        }
    }
    return product;
}

auto tokenize(const std::string_view expression) -> std::vector<std::string> {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < expression.size()) {
        const char current = expression[index];
        if (current == ' ') {
            ++index;
            continue;
        }
        if (current == '(' || current == ')' || current == '+' || current == '-' || current == '*') {
            tokens.emplace_back(1, current);
            ++index;
            continue;
        }

        std::size_t end = index;
        while (end < expression.size() && std::isalnum(static_cast<unsigned char>(expression[end])) != 0) {
            ++end;
        }
        tokens.emplace_back(expression.substr(index, end - index));
        index = end;
    }
    return tokens;
}

auto term_degree(const std::string_view term) -> int {
    if (term.empty()) {
        return 0;
    }
    return static_cast<int>(std::count(term.begin(), term.end(), '*')) + 1;
}

class ExpressionParser {
public:
    ExpressionParser(std::vector<std::string> tokens, std::map<std::string, long long> values)
        : tokens_(std::move(tokens)), values_(std::move(values)) {}

    [[nodiscard]] auto parse() -> Polynomial {
        return parse_expression();
    }

private:
    auto parse_expression() -> Polynomial {
        Polynomial result = parse_term();
        while (true) {
            const std::string_view operation = peek();
            if (operation != "+" && operation != "-") {
                break;
            }
            const std::string sign_token = take();
            const Polynomial right = parse_term();
            const long long sign = sign_token == "+" ? 1 : -1;
            for (const auto& [term, coefficient] : right) {
                result[term] += sign * coefficient;
            }
        }
        return result;
    }

    auto parse_term() -> Polynomial {
        Polynomial result = parse_factor();
        while (peek() == "*") {
            take();
            result = multiply_polynomials(result, parse_factor());
        }
        return result;
    }

    auto parse_factor() -> Polynomial {
        if (peek() == "(") {
            take();
            Polynomial inner = parse_expression();
            take();
            return inner;
        }

        const std::string token = take();
        if (std::isdigit(static_cast<unsigned char>(token.front())) != 0) {
            return Polynomial{{std::string(), std::stoll(token)}};
        }
        const auto found = values_.find(token);
        if (found != values_.end()) {
            return Polynomial{{std::string(), found->second}};
        }
        return Polynomial{{token, 1}};
    }

    [[nodiscard]] auto peek() const -> std::string_view {
        if (pos_ >= tokens_.size()) {
            return {};
        }
        return tokens_[pos_];
    }

    auto take() -> std::string {
        return tokens_[pos_++];
    }

    std::vector<std::string> tokens_;
    std::size_t pos_ = 0;
    std::map<std::string, long long> values_;
};

}  // namespace

class Solution {
public:
    auto basicCalculatorIV(std::string expression, std::vector<std::string>& evalvars, std::vector<int>& evalints) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::map<std::string, long long> values;
        for (std::size_t index = 0; index < evalvars.size(); ++index) {
            values[evalvars[index]] = static_cast<long long>(evalints[index]);
        }

        ExpressionParser parser(tokenize(expression), std::move(values));
        const Polynomial polynomial = parser.parse();

        std::vector<std::pair<std::string, long long>> terms;
        for (const auto& [term, coefficient] : polynomial) {
            if (coefficient != 0) {
                terms.emplace_back(term, coefficient);
            }
        }

        std::ranges::sort(terms, [](const std::pair<std::string, long long>& left, const std::pair<std::string, long long>& right) -> bool {
            const int left_degree = term_degree(left.first);
            const int right_degree = term_degree(right.first);
            if (left_degree != right_degree) {
                return left_degree > right_degree;
            }
            return left.first < right.first;
        });

        std::vector<std::string> answer;
        answer.reserve(terms.size());
        for (const auto& [term, coefficient] : terms) {
            if (term.empty()) {
                answer.push_back(std::to_string(coefficient));
            } else {
                answer.push_back(std::to_string(coefficient) + "*" + term);
            }
        }
        return answer;
    }
};
