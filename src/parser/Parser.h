#pragma once
#include <vector>
#include <memory>
#include "../utils/Token.h"
#include "../utils/ErrorTable.h"
#include "../ast/ASTNode.h"

class Parser {
public:
    Parser(const std::vector<Token>& tokens, ErrorTable& errorTable);

    // Punto de entrada — parsea el programa completo
    std::unique_ptr<ASTNode> parse();

private:
    const std::vector<Token>& tokens;
    int                        pos;
    ErrorTable&                errorTable;

    // ── Navegación ──────────────────────────────────────────
    const Token& current() const;
    const Token& peek(int offset = 1) const;
    const Token& advance();

    // Consume el token actual si coincide con el tipo esperado
    // Si no coincide, registra error sintáctico
    const Token& expect(TokenType type, const std::string& errorMsg);

    bool check(TokenType type) const;
    bool match(TokenType type);        // Consume si coincide

    // ── Reglas gramaticales ──────────────────────────────────
    std::unique_ptr<ASTNode> parseProgram();
    std::unique_ptr<ASTNode> parseStatement();
    std::unique_ptr<ASTNode> parseDeclaration();
    std::unique_ptr<ASTNode> parseAssignment();
    std::unique_ptr<ASTNode> parseInvokeStmt();
    std::unique_ptr<ASTNode> parseIfStmt();
    std::unique_ptr<ASTNode> parseRitualStmt();

    // ── Expresiones (por precedencia) ────────────────────────
    std::unique_ptr<ASTNode> parseExpression();
    std::unique_ptr<ASTNode> parseLogicExpr();
    std::unique_ptr<ASTNode> parseCompareExpr();
    std::unique_ptr<ASTNode> parseAddExpr();
    std::unique_ptr<ASTNode> parseMulExpr();
    std::unique_ptr<ASTNode> parseUnaryExpr();
    std::unique_ptr<ASTNode> parsePrimary();
};