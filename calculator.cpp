#include <iostream>
#include <string>
#include <memory>
#include <stack>
#include <cctype>
#include <stdexcept>
#include <any>

// Forward declaration
class Visitor;

// Abstract Expression Node
class Expression {
public:
    virtual ~Expression() = default;
    virtual std::any accept(Visitor& visitor) = 0;
};

// Number Expression
class NumberExpr : public Expression {
public:
    double value;
    
    NumberExpr(double val) : value(val) {}
    
    std::any accept(Visitor& visitor) override;
};

// Binary Operation Expression
class BinaryExpr : public Expression {
public:
    char op;
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
    
    BinaryExpr(char operation, std::unique_ptr<Expression> l, std::unique_ptr<Expression> r)
        : op(operation), left(std::move(l)), right(std::move(r)) {}
    
    std::any accept(Visitor& visitor) override;
};

// Visitor Interface
class Visitor {
public:
    virtual ~Visitor() = default;
    virtual std::any visitNumber(NumberExpr& expr) = 0;
    virtual std::any visitBinary(BinaryExpr& expr) = 0;
};

// Implement accept methods
std::any NumberExpr::accept(Visitor& visitor) {
    return visitor.visitNumber(*this);
}

std::any BinaryExpr::accept(Visitor& visitor) {
    return visitor.visitBinary(*this);
}

// Evaluator Visitor
class Evaluator : public Visitor {
public:
    std::any visitNumber(NumberExpr& expr) override {
        return expr.value;
    }
    
    std::any visitBinary(BinaryExpr& expr) override {
        double left_val = std::any_cast<double>(expr.left->accept(*this));
        double right_val = std::any_cast<double>(expr.right->accept(*this));
        
        switch (expr.op) {
            case '+': return left_val + right_val;
            case '-': return left_val - right_val;
            case '*': return left_val * right_val;
            case '/': 
                if (right_val == 0) {
                    throw std::runtime_error("Division by zero");
                }
                return left_val / right_val;
            default:
                throw std::runtime_error("Unknown operator");
        }
    }
};

// Parser for arithmetic expressions
class Parser {
private:
    std::string input;
    size_t pos;
    
    void skipWhitespace() {
        while (pos < input.length() && std::isspace(input[pos])) {
            pos++;
        }
    }
    
    char peek() {
        skipWhitespace();
        if (pos >= input.length()) return '\0';
        return input[pos];
    }
    
    char consume() {
        skipWhitespace();
        if (pos >= input.length()) return '\0';
        return input[pos++];
    }
    
    std::unique_ptr<Expression> parseNumber() {
        skipWhitespace();
        std::string numStr;
        bool hasDecimal = false;
        
        if (pos < input.length() && (input[pos] == '-' || input[pos] == '+')) {
            numStr += input[pos++];
        }
        
        while (pos < input.length() && (std::isdigit(input[pos]) || input[pos] == '.')) {
            if (input[pos] == '.') {
                if (hasDecimal) break;
                hasDecimal = true;
            }
            numStr += input[pos++];
        }
        
        if (numStr.empty() || numStr == "-" || numStr == "+") {
            throw std::runtime_error("Invalid number");
        }
        
        return std::make_unique<NumberExpr>(std::stod(numStr));
    }
    
    std::unique_ptr<Expression> parsePrimary() {
        skipWhitespace();
        
        if (peek() == '(') {
            consume(); // consume '('
            auto expr = parseExpression();
            if (consume() != ')') {
                throw std::runtime_error("Expected ')'");
            }
            return expr;
        }
        
        return parseNumber();
    }
    
    std::unique_ptr<Expression> parseMultiplicative() {
        auto left = parsePrimary();
        
        while (true) {
            char op = peek();
            if (op != '*' && op != '/') break;
            
            consume();
            auto right = parsePrimary();
            left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
        }
        
        return left;
    }
    
    std::unique_ptr<Expression> parseExpression() {
        auto left = parseMultiplicative();
        
        while (true) {
            char op = peek();
            if (op != '+' && op != '-') break;
            
            consume();
            auto right = parseMultiplicative();
            left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
        }
        
        return left;
    }
    
public:
    Parser(const std::string& expr) : input(expr), pos(0) {}
    
    std::unique_ptr<Expression> parse() {
        return parseExpression();
    }
};

int main() {
    std::string line;
    
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        
        try {
            Parser parser(line);
            auto expr = parser.parse();
            
            Evaluator evaluator;
            double result = std::any_cast<double>(expr->accept(evaluator));
            
            // Check if result is an integer
            if (result == static_cast<int>(result)) {
                std::cout << static_cast<int>(result) << std::endl;
            } else {
                std::cout << result << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 1;
        }
    }
    
    return 0;
}
