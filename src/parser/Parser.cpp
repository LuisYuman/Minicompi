#include "Parser.h"
#include <stdexcept>

// ─── Constructor ─────────────────────────────────────────────────────────────
Parser::Parser(const std::vector<Token>& tokens, ErrorTable& errorTable)
    : tokens(tokens), pos(0), errorTable(errorTable) {}

// ─── Navegación ──────────────────────────────────────────────────────────────
const Token& Parser::current() const {
    return tokens[pos];
}

const Token& Parser::peek(int offset) const {
    int idx = pos + offset;
    if (idx >= (int)tokens.size()) return tokens.back();
    return tokens[idx];
}

const Token& Parser::advance() {
    const Token& t = tokens[pos];
    if (pos < (int)tokens.size() - 1) pos++;
    return t;
}

bool Parser::check(TokenType type) const {
    return current().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) { advance(); return true; }
    return false;
}

const Token& Parser::expect(TokenType type, const std::string& errorMsg) {
    if (check(type)) return advance();
    errorTable.addError(ErrorType::SYNTACTIC, errorMsg,
                        current().line, current().column);
    // Retorna el token actual para no detener el parseo
    return current();
}

// ─── Punto de entrada ────────────────────────────────────────────────────────
std::unique_ptr<ASTNode> Parser::parse() {
    return parseProgram();
}

// ─── program ::= "grimoire" IDENTIFIER "{" statement_list "}" ────────────────
std::unique_ptr<ASTNode> Parser::parseProgram() {
    expect(TokenType::GRIMOIRE, "Se esperaba 'grimoire' al inicio del programa");

    std::string programName = current().value;
    expect(TokenType::IDENTIFIER, "Se esperaba el nombre del programa después de 'grimoire'");

    auto programNode = std::make_unique<ASTNode>(NodeType::PROGRAM, programName);

    expect(TokenType::LBRACE, "Se esperaba '{' después del nombre del programa");

    // Parsear todas las instrucciones dentro del bloque
    while (!check(TokenType::RBRACE) && !check(TokenType::END_OF_FILE)) {
        auto stmt = parseStatement();
        if (stmt) programNode->addChild(std::move(stmt));
    }

    expect(TokenType::RBRACE, "Se esperaba '}' para cerrar el programa");
    return programNode;
}

// ─── statement ───────────────────────────────────────────────────────────────
std::unique_ptr<ASTNode> Parser::parseStatement() {
    if (check(TokenType::RUNE) || check(TokenType::FORGED))
        return parseDeclaration();

    if (check(TokenType::INVOKE))
        return parseInvokeStmt();

    if (check(TokenType::IFCAST))
        return parseIfStmt();

    if (check(TokenType::RITUAL))
        return parseRitualStmt();

    // Asignación: IDENTIFIER ":=" expression ";"
    if (check(TokenType::IDENTIFIER))
        return parseAssignment();

    // Token inesperado — registrar error y avanzar para continuar
    errorTable.addError(ErrorType::SYNTACTIC,
        "Instrucción inválida: token inesperado '" + current().value + "'",
        current().line, current().column);
    advance();
    return nullptr;
}

// ─── declaration ::= ("rune"|"forged") type IDENTIFIER ":=" expression ";" ──
std::unique_ptr<ASTNode> Parser::parseDeclaration() {
    bool isConst = check(TokenType::FORGED);
    advance(); // consume "rune" o "forged"

    // Tipo de dato
    std::string typeName = current().value;
    if (!check(TokenType::STONE) && !check(TokenType::EMBER) &&
        !check(TokenType::SCROLL) && !check(TokenType::TRUTH)) {
        errorTable.addError(ErrorType::SYNTACTIC,
            "Se esperaba un tipo (stone, ember, scroll, truth) después de 'rune'",
            current().line, current().column);
    } else {
        advance();
    }

    // Nombre de la variable
    std::string varName = current().value;
    expect(TokenType::IDENTIFIER, "Se esperaba un identificador después del tipo");

    std::string label = (isConst ? "forged:" : "") + typeName + " " + varName;
    auto declNode = std::make_unique<ASTNode>(NodeType::DECLARATION, label);

    expect(TokenType::ASSIGN, "Se esperaba ':=' en la declaración");

    // Valor inicial
    auto expr = parseExpression();
    if (expr) declNode->addChild(std::move(expr));

    expect(TokenType::SEMICOLON, "Se esperaba ';' al final de la declaración");
    return declNode;
}

// ─── assignment ::= IDENTIFIER ":=" expression ";" ───────────────────────────
std::unique_ptr<ASTNode> Parser::parseAssignment() {
    std::string varName = current().value;
    advance(); // consume IDENTIFIER

    auto assignNode = std::make_unique<ASTNode>(NodeType::ASSIGNMENT, varName);

    expect(TokenType::ASSIGN, "Se esperaba ':=' en la asignación");

    auto expr = parseExpression();
    if (expr) assignNode->addChild(std::move(expr));

    expect(TokenType::SEMICOLON, "Se esperaba ';' al final de la asignación");
    return assignNode;
}

// ─── invoke_stmt ::= "invoke" "(" expression ")" ";" ─────────────────────────
std::unique_ptr<ASTNode> Parser::parseInvokeStmt() {
    advance(); // consume "invoke"
    auto invokeNode = std::make_unique<ASTNode>(NodeType::INVOKE);

    expect(TokenType::LPAREN, "Se esperaba '(' después de 'invoke'");

    auto expr = parseExpression();
    if (expr) invokeNode->addChild(std::move(expr));

    expect(TokenType::RPAREN, "Se esperaba ')' para cerrar 'invoke'");
    expect(TokenType::SEMICOLON, "Se esperaba ';' después de 'invoke'");
    return invokeNode;
}

// ─── if_stmt ::= "ifcast" "(" expression ")" "{" stmts "}" ("elsewise" "{" stmts "}")? ──
std::unique_ptr<ASTNode> Parser::parseIfStmt() {
    advance(); // consume "ifcast"
    auto ifNode = std::make_unique<ASTNode>(NodeType::IF_STMT);

    expect(TokenType::LPAREN, "Se esperaba '(' después de 'ifcast'");
    auto condition = parseExpression();
    if (condition) ifNode->addChild(std::move(condition));
    expect(TokenType::RPAREN, "Se esperaba ')' para cerrar la condición de 'ifcast'");

    expect(TokenType::LBRACE, "Se esperaba '{' para abrir el bloque 'ifcast'");
    while (!check(TokenType::RBRACE) && !check(TokenType::END_OF_FILE)) {
        auto stmt = parseStatement();
        if (stmt) ifNode->addChild(std::move(stmt));
    }
    expect(TokenType::RBRACE, "Se esperaba '}' para cerrar el bloque 'ifcast'");

    // Bloque elsewise opcional
    if (check(TokenType::ELSEWISE)) {
        advance(); // consume "elsewise"
        expect(TokenType::LBRACE, "Se esperaba '{' después de 'elsewise'");
        while (!check(TokenType::RBRACE) && !check(TokenType::END_OF_FILE)) {
            auto stmt = parseStatement();
            if (stmt) ifNode->addChild(std::move(stmt));
        }
        expect(TokenType::RBRACE, "Se esperaba '}' para cerrar el bloque 'elsewise'");
    }

    return ifNode;
}

// ─── ritual_stmt ::= "ritual" "(" expression ")" "{" stmts "}" ───────────────
std::unique_ptr<ASTNode> Parser::parseRitualStmt() {
    advance(); // consume "ritual"
    auto ritualNode = std::make_unique<ASTNode>(NodeType::RITUAL_STMT);

    expect(TokenType::LPAREN, "Se esperaba '(' después de 'ritual'");
    auto condition = parseExpression();
    if (condition) ritualNode->addChild(std::move(condition));
    expect(TokenType::RPAREN, "Se esperaba ')' para cerrar la condición de 'ritual'");

    expect(TokenType::LBRACE, "Se esperaba '{' para abrir el bloque 'ritual'");
    while (!check(TokenType::RBRACE) && !check(TokenType::END_OF_FILE)) {
        auto stmt = parseStatement();
        if (stmt) ritualNode->addChild(std::move(stmt));
    }
    expect(TokenType::RBRACE, "Se esperaba '}' para cerrar el bloque 'ritual'");

    return ritualNode;
}

// ─── Expresiones (precedencia de menor a mayor) ───────────────────────────────

std::unique_ptr<ASTNode> Parser::parseExpression() {
    return parseLogicExpr();
}

// logic_expr ::= compare_expr (("&&" | "||") compare_expr)*
std::unique_ptr<ASTNode> Parser::parseLogicExpr() {
    auto left = parseCompareExpr();

    while (check(TokenType::AND) || check(TokenType::OR)) {
        std::string op = current().value;
        advance();
        auto right = parseCompareExpr();
        auto opNode = std::make_unique<ASTNode>(NodeType::BINARY_OP, op);
        opNode->addChild(std::move(left));
        opNode->addChild(std::move(right));
        left = std::move(opNode);
    }

    return left;
}

// compare_expr ::= add_expr (("==" | "!=" | "<" | ">" | "<=" | ">=") add_expr)*
std::unique_ptr<ASTNode> Parser::parseCompareExpr() {
    auto left = parseAddExpr();

    while (check(TokenType::EQUAL)   || check(TokenType::NOT_EQUAL) ||
           check(TokenType::LESS)    || check(TokenType::GREATER)   ||
           check(TokenType::LESS_EQUAL) || check(TokenType::GREATER_EQUAL)) {
        std::string op = current().value;
        advance();
        auto right = parseAddExpr();
        auto opNode = std::make_unique<ASTNode>(NodeType::BINARY_OP, op);
        opNode->addChild(std::move(left));
        opNode->addChild(std::move(right));
        left = std::move(opNode);
    }

    return left;
}

// add_expr ::= mul_expr (("+" | "-") mul_expr)*
std::unique_ptr<ASTNode> Parser::parseAddExpr() {
    auto left = parseMulExpr();

    while (check(TokenType::PLUS) || check(TokenType::MINUS)) {
        std::string op = current().value;
        advance();
        auto right = parseMulExpr();
        auto opNode = std::make_unique<ASTNode>(NodeType::BINARY_OP, op);
        opNode->addChild(std::move(left));
        opNode->addChild(std::move(right));
        left = std::move(opNode);
    }

    return left;
}

// mul_expr ::= unary_expr (("*" | "/") unary_expr)*
std::unique_ptr<ASTNode> Parser::parseMulExpr() {
    auto left = parseUnaryExpr();

    while (check(TokenType::MULTIPLY) || check(TokenType::DIVIDE)) {
        std::string op = current().value;
        advance();
        auto right = parseUnaryExpr();
        auto opNode = std::make_unique<ASTNode>(NodeType::BINARY_OP, op);
        opNode->addChild(std::move(left));
        opNode->addChild(std::move(right));
        left = std::move(opNode);
    }

    return left;
}

// unary_expr ::= "!" unary_expr | primary
std::unique_ptr<ASTNode> Parser::parseUnaryExpr() {
    if (check(TokenType::NOT)) {
        std::string op = current().value;
        advance();
        auto operand = parseUnaryExpr();
        auto unaryNode = std::make_unique<ASTNode>(NodeType::UNARY_OP, op);
        unaryNode->addChild(std::move(operand));
        return unaryNode;
    }
    return parsePrimary();
}

// primary ::= literal | IDENTIFIER | "(" expression ")"
std::unique_ptr<ASTNode> Parser::parsePrimary() {
    // Entero
    if (check(TokenType::INTEGER_LITERAL)) {
        auto node = std::make_unique<ASTNode>(NodeType::INTEGER_LITERAL, current().value);
        advance();
        return node;
    }

    // Decimal
    if (check(TokenType::FLOAT_LITERAL)) {
        auto node = std::make_unique<ASTNode>(NodeType::FLOAT_LITERAL, current().value);
        advance();
        return node;
    }

    // Cadena
    if (check(TokenType::STRING_LITERAL)) {
        auto node = std::make_unique<ASTNode>(NodeType::STRING_LITERAL, current().value);
        advance();
        return node;
    }

    // Booleanos
    if (check(TokenType::LIGHT) || check(TokenType::SHADOW)) {
        auto node = std::make_unique<ASTNode>(NodeType::BOOL_LITERAL, current().value);
        advance();
        return node;
    }

    // Identificador
    if (check(TokenType::IDENTIFIER)) {
        auto node = std::make_unique<ASTNode>(NodeType::IDENTIFIER, current().value);
        advance();
        return node;
    }

    // Expresión entre paréntesis
    if (check(TokenType::LPAREN)) {
        advance(); // consume "("
        auto expr = parseExpression();
        expect(TokenType::RPAREN, "Se esperaba ')' para cerrar la expresión");
        return expr;
    }

    // Nada válido encontrado
    errorTable.addError(ErrorType::SYNTACTIC,
        "Se esperaba una expresión, se encontró: '" + current().value + "'",
        current().line, current().column);
    advance();
    return nullptr;
}