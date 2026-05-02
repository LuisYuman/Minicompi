#pragma once
#include <iostream>
#include <string>
#include "ASTNode.h"

class ASTPrinter {
public:
    // Imprime el árbol completo con indentación visual
    void print(const ASTNode* node, int depth = 0, bool isLast = true) {
        if (!node) return;

        // Construir el prefijo visual del árbol
        std::string prefix = buildPrefix(depth, isLast);
        std::cout << prefix << nodeLabel(node) << "\n";

        for (size_t i = 0; i < node->children.size(); ++i) {
            bool last = (i == node->children.size() - 1);
            print(node->children[i].get(), depth + 1, last);
        }
    }

private:
    std::string buildPrefix(int depth, bool isLast) {
        if (depth == 0) return "";
        std::string prefix;
        for (int i = 0; i < depth - 1; ++i)
            prefix += "│   ";
        prefix += (isLast ? "└── " : "├── ");
        return prefix;
    }

    std::string nodeLabel(const ASTNode* node) {
        switch (node->type) {
            case NodeType::PROGRAM:          return "[PROGRAM] grimoire " + node->value;
            case NodeType::DECLARATION:      return "[DECL] rune " + node->value;
            case NodeType::ASSIGNMENT:       return "[ASSIGN] " + node->value + " :=";
            case NodeType::INVOKE:           return "[INVOKE]";
            case NodeType::IF_STMT:          return "[IFCAST]";
            case NodeType::RITUAL_STMT:      return "[RITUAL]";
            case NodeType::BINARY_OP:        return "[OP] " + node->value;
            case NodeType::UNARY_OP:         return "[UNARY] " + node->value;
            case NodeType::IDENTIFIER:       return "[ID] " + node->value;
            case NodeType::INTEGER_LITERAL:  return "[INT] " + node->value;
            case NodeType::FLOAT_LITERAL:    return "[FLOAT] " + node->value;
            case NodeType::STRING_LITERAL:   return "[STR] \"" + node->value + "\"";
            case NodeType::BOOL_LITERAL:     return "[BOOL] " + node->value;
            default:                         return "[?] " + node->value;
        }
    }
};