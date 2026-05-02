#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "lexer/Lexer.h"
#include "parser/Parser.h"
#include "ast/ASTPrinter.h"
#include "utils/Token.h"
#include "utils/ErrorTable.h"
#include "utils/SymbolTable.h"

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo: " << path << "\n";
        exit(1);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string tokenTypeName(TokenType type) {
    switch (type) {
        case TokenType::GRIMOIRE:         return "GRIMOIRE";
        case TokenType::RUNE:             return "RUNE";
        case TokenType::STONE:            return "STONE";
        case TokenType::EMBER:            return "EMBER";
        case TokenType::SCROLL:           return "SCROLL";
        case TokenType::TRUTH:            return "TRUTH";
        case TokenType::LIGHT:            return "LIGHT";
        case TokenType::SHADOW:           return "SHADOW";
        case TokenType::IFCAST:           return "IFCAST";
        case TokenType::ELSEWISE:         return "ELSEWISE";
        case TokenType::RITUAL:           return "RITUAL";
        case TokenType::INVOKE:           return "INVOKE";
        case TokenType::YIELD:            return "YIELD";
        case TokenType::VOID:             return "VOID";
        case TokenType::FORGED:           return "FORGED";
        case TokenType::CHANNEL:          return "CHANNEL";
        case TokenType::INTEGER_LITERAL:  return "INTEGER";
        case TokenType::FLOAT_LITERAL:    return "FLOAT";
        case TokenType::STRING_LITERAL:   return "STRING";
        case TokenType::IDENTIFIER:       return "IDENTIFIER";
        case TokenType::PLUS:             return "PLUS";
        case TokenType::MINUS:            return "MINUS";
        case TokenType::MULTIPLY:         return "MULTIPLY";
        case TokenType::DIVIDE:           return "DIVIDE";
        case TokenType::ASSIGN:           return "ASSIGN";
        case TokenType::EQUAL:            return "EQUAL";
        case TokenType::NOT_EQUAL:        return "NOT_EQUAL";
        case TokenType::LESS:             return "LESS";
        case TokenType::GREATER:          return "GREATER";
        case TokenType::LESS_EQUAL:       return "LESS_EQUAL";
        case TokenType::GREATER_EQUAL:    return "GREATER_EQUAL";
        case TokenType::AND:              return "AND";
        case TokenType::OR:               return "OR";
        case TokenType::NOT:              return "NOT";
        case TokenType::LPAREN:           return "LPAREN";
        case TokenType::RPAREN:           return "RPAREN";
        case TokenType::LBRACE:           return "LBRACE";
        case TokenType::RBRACE:           return "RBRACE";
        case TokenType::SEMICOLON:        return "SEMICOLON";
        case TokenType::COMMA:            return "COMMA";
        case TokenType::END_OF_FILE:      return "EOF";
        case TokenType::UNKNOWN:          return "UNKNOWN";
        default:                          return "???";
    }
}

int main(int argc, char* argv[]) {
    system("chcp 65001 > nul");

    if (argc < 2) {
        std::cerr << "Uso: ./runescript <archivo.rune>\n";
        return 1;
    }

    std::string source = readFile(argv[1]);

    ErrorTable  errorTable;
    SymbolTable symbolTable;

    // ── Análisis Léxico ──────────────────────────────────────
    Lexer lexer(source, errorTable, symbolTable);
    std::vector<Token> tokens = lexer.tokenize();

    std::cout << "\n=== TOKENS ENCONTRADOS ===\n";
    std::cout << std::left
              << std::setw(20) << "TIPO"
              << std::setw(20) << "VALOR"
              << std::setw(8)  << "LINEA"
              << "COLUMNA\n";
    std::cout << std::string(55, '-') << "\n";

    for (const auto& token : tokens) {
        std::cout << std::left
                  << std::setw(20) << tokenTypeName(token.type)
                  << std::setw(20) << token.value
                  << std::setw(8)  << token.line
                  << token.column  << "\n";
    }

    // ── Análisis Sintáctico ──────────────────────────────────
    Parser parser(tokens, errorTable);
    auto ast = parser.parse();

    // ── Árbol de Derivación ──────────────────────────────────
    if (ast) {
        std::cout << "\n=== ARBOL DE DERIVACION ===\n";
        ASTPrinter printer;
        printer.print(ast.get());
    }

    // ── Tablas finales ───────────────────────────────────────
    symbolTable.print();
    errorTable.print();

    return errorTable.hasErrors() ? 1 : 0;
}