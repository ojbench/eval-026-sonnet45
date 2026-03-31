#include "calculator.h"
#include <stdexcept>
#include <cmath>

// Accept methods for each node type
std::any NumberNode::accept(Visitor& visitor) {
    return visitor.visitNumber(this);
}

std::any BinaryOpNode::accept(Visitor& visitor) {
    return visitor.visitBinaryOp(this);
}

std::any UnaryOpNode::accept(Visitor& visitor) {
    return visitor.visitUnaryOp(this);
}

// Evaluation visitor implementation
std::any EvalVisitor::visitNumber(NumberNode* node) {
    return node->value;
}

std::any EvalVisitor::visitBinaryOp(BinaryOpNode* node) {
    double leftVal = std::any_cast<double>(node->left->accept(*this));
    double rightVal = std::any_cast<double>(node->right->accept(*this));

    switch (node->op) {
        case '+':
            return leftVal + rightVal;
        case '-':
            return leftVal - rightVal;
        case '*':
            return leftVal * rightVal;
        case '/':
            if (rightVal == 0) {
                throw std::runtime_error("Division by zero");
            }
            return leftVal / rightVal;
        default:
            throw std::runtime_error("Unknown operator");
    }
}

std::any EvalVisitor::visitUnaryOp(UnaryOpNode* node) {
    double val = std::any_cast<double>(node->operand->accept(*this));

    switch (node->op) {
        case '+':
            return val;
        case '-':
            return -val;
        default:
            throw std::runtime_error("Unknown unary operator");
    }
}
