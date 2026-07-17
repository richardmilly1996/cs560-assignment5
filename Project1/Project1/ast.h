#pragma once
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <stdexcept>
#include <cmath>

class Environment {
    std::map<std::string, double> vars;
public:
    void define(const std::string& name, double value) {
        if (vars.find(name) != vars.end()) {
            throw std::runtime_error("Immutability error, variable '" + name + "' is already defined.");
        }
        vars[name] = value;
    }

    double get(const std::string& name) {
        if (vars.find(name) == vars.end()) {
            throw std::runtime_error("Undefined variable: " + name);
        }
        return vars[name];
    }
};

class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual double eval(Environment& env) = 0;
    virtual bool isDeclaration() const { return false; }
};

class NumberNode : public ASTNode {
    double value;
public:
    NumberNode(double val) : value(val) {}
    double eval(Environment&) override { return value; }
};

class VariableNode : public ASTNode {
    std::string name;
public:
    VariableNode(const std::string& name) : name(name) {}
    double eval(Environment& env) override { return env.get(name); }
};

class BinaryOpNode : public ASTNode {
    char op;
    std::unique_ptr<ASTNode> left, right;
public:
    BinaryOpNode(char op, std::unique_ptr<ASTNode> l, std::unique_ptr<ASTNode> r)
        : op(op), left(std::move(l)), right(std::move(r)) {
    }

    double eval(Environment& env) override {
        double l = left->eval(env);
        double r = right->eval(env);
        if (op == '+') return l + r;
        if (op == '-') return l - r;
        if (op == '*') return l * r;
        if (op == '/') return l / r;
        return 0;
    }
};

class BuiltinCallNode : public ASTNode {
    std::string name;
    std::vector<std::unique_ptr<ASTNode>> args;
public:
    BuiltinCallNode(const std::string& name, std::vector<std::unique_ptr<ASTNode>> args)
        : name(name), args(std::move(args)) {
    }

    double eval(Environment& env) override {
        std::vector<double> vals;
        for (auto& arg : args) vals.push_back(arg->eval(env));

        if (name == "pow") return std::pow(vals[0], vals[1]);
        if (name == "max") return std::max(vals[0], vals[1]);
        if (name == "min") return std::min(vals[0], vals[1]);
        if (name == "abs") return std::abs(vals[0]);
        throw std::runtime_error("Unknown function: " + name);
    }
};

class VarDeclNode : public ASTNode {
    std::string name;
    std::unique_ptr<ASTNode> expr;
public:
    VarDeclNode(const std::string& name, std::unique_ptr<ASTNode> expr)
        : name(name), expr(std::move(expr)) {
    }

    bool isDeclaration() const override { return true; }
    double eval(Environment& env) override {
        double val = expr->eval(env);
        env.define(name, val);
        return val;
    }
};