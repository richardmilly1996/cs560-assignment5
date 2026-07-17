#pragma once
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>

enum class TokenType {
    NUMBER, IDENT, PLUS, MINUS, MUL, DIV,
    LPAREN, RPAREN, COMMA, ASSIGN, VAR, END_OF_FILE
};

struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
    std::string input;
    size_t pos = 0;

public:
    Lexer(const std::string& input) : input(input) {}

    std::vector<Token> tokenize() {
        std::vector<Token> tokens;
        while (pos < input.length()) {
            char c = input[pos];
            if (std::isspace(c)) {
                pos++;
            }
            else if (std::isdigit(c) || c == '.') {
                tokens.push_back({ TokenType::NUMBER, readNumber() });
            }
            else if (std::isalpha(c)) {
                std::string word = readIdentifier();
                if (word == "var") tokens.push_back({ TokenType::VAR, word });
                else tokens.push_back({ TokenType::IDENT, word });
            }
            else {
                switch (c) {
                case '+': tokens.push_back({ TokenType::PLUS, "+" }); break;
                case '-': tokens.push_back({ TokenType::MINUS, "-" }); break;
                case '*': tokens.push_back({ TokenType::MUL, "*" }); break;
                case '/': tokens.push_back({ TokenType::DIV, "/" }); break;
                case '(': tokens.push_back({ TokenType::LPAREN, "(" }); break;
                case ')': tokens.push_back({ TokenType::RPAREN, ")" }); break;
                case ',': tokens.push_back({ TokenType::COMMA, "," }); break;
                case '=': tokens.push_back({ TokenType::ASSIGN, "=" }); break;
                default: throw std::runtime_error("Unknown character");
                }
                pos++;
            }
        }
        tokens.push_back({ TokenType::END_OF_FILE, "" });
        return tokens;
    }

private:
    std::string readNumber() {
        size_t start = pos;
        while (pos < input.length() && (std::isdigit(input[pos]) || input[pos] == '.')) pos++;
        return input.substr(start, pos - start);
    }

    std::string readIdentifier() {
        size_t start = pos;
        while (pos < input.length() && std::isalnum(input[pos])) pos++;
        return input.substr(start, pos - start);
    }
};