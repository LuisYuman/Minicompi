#pragma once
#include <string>
#include <vector>
#include <memory>

// Tipos de nodo del árbol
enum class NodeType {
    PROGRAM,
    DECLARATION,
    ASSIGNMENT,
    INVOKE,
    IF_STMT,
    RITUAL_STMT,
    BINARY_OP,
    UNARY_OP,
    IDENTIFIER,
    INTEGER_LITERAL,
    FLOAT_LITERAL,
    STRING_LITERAL,
    BOOL_LITERAL
};

// Nodo base del AST
struct ASTNode {
    NodeType                            type;
    std::string                         value;   // valor del nodo (operador, nombre, literal)
    std::vector<std::unique_ptr<ASTNode>> children;

    ASTNode(NodeType type, std::string value = "")
        : type(type), value(std::move(value)) {}

    // Agrega un hijo al nodo
    void addChild(std::unique_ptr<ASTNode> child) {
        children.push_back(std::move(child));
    }
};