#pragma once
#include "lexer.h"
#include "ast.h"

class Parser {
    std::vector<Token> tokens;
    size_t pos = 0;

    Token current() { return tokens[pos]; }

    void consume(TokenType type) {
        if (current().type == type) pos++;
        else throw std::runtime_error("Syntax error");
    }

public:
    Parser(const std::vector<Token>& tokens) : tokens(tokens) {}

    std::unique_ptr<ASTNode> parse() {
        if (current().type == TokenType::VAR) return parseVarDecl();
        return parseExpression();
    }

private:
    std::unique_ptr<ASTNode> parseVarDecl() {
        consume(TokenType::VAR);
        std::string name = current().value;
        consume(TokenType::IDENT);
        consume(TokenType::ASSIGN);
        return std::make_unique<VarDeclNode>(name, parseExpression());
    }

    std::unique_ptr<ASTNode> parseExpression() {
        auto node = parseTerm();
        while (current().type == TokenType::PLUS || current().type == TokenType::MINUS) {
            char op = current().type == TokenType::PLUS ? '+' : '-';
            pos++;
            node = std::make_unique<BinaryOpNode>(op, std::move(node), parseTerm());
        }
        return node;
    }

    std::unique_ptr<ASTNode> parseTerm() {
        auto node = parseFactor();
        while (current().type == TokenType::MUL || current().type == TokenType::DIV) {
            char op = current().type == TokenType::MUL ? '*' : '/';
            pos++;
            node = std::make_unique<BinaryOpNode>(op, std::move(node), parseFactor());
        }
        return node;
    }

    std::unique_ptr<ASTNode> parseFactor() {
        Token t = current();
        if (t.type == TokenType::NUMBER) {
            pos++;
            return std::make_unique<NumberNode>(std::stod(t.value));
        }
        if (t.type == TokenType::IDENT) {
            pos++;
            if (current().type == TokenType::LPAREN) { 
                consume(TokenType::LPAREN);
                std::vector<std::unique_ptr<ASTNode>> args;
                if (current().type != TokenType::RPAREN) {
                    args.push_back(parseExpression());
                    while (current().type == TokenType::COMMA) {
                        pos++;
                        args.push_back(parseExpression());
                    }
                }
                consume(TokenType::RPAREN);
                return std::make_unique<BuiltinCallNode>(t.value, std::move(args));
            }
            return std::make_unique<VariableNode>(t.value);
        }
        if (t.type == TokenType::LPAREN) {
            pos++;
            auto node = parseExpression();
            consume(TokenType::RPAREN);
            return node;
        }
        if (t.type == TokenType::MINUS) {
            pos++;
            return std::make_unique<BinaryOpNode>('*', std::make_unique<NumberNode>(-1.0), parseFactor());
        }

        throw std::runtime_error("Unexpected token");
    }
};