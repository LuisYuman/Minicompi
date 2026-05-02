#pragma once
#include <string>
#include <vector>
#include "../utils/Token.h"
#include "../utils/ErrorTable.h"
#include "../utils/SymbolTable.h"

class Lexer {
public:
    Lexer(const std::string& source, ErrorTable& errorTable, SymbolTable& symbolTable);

    // Tokeniza todo el source y retorna la lista de tokens
    std::vector<Token> tokenize();

private:
    std::string  source;
    int          pos;       // Posición actual en el source
    int          line;
    int          column;
    ErrorTable&  errorTable;
    SymbolTable& symbolTable;

    // Helpers de navegación
    char current() const;
    char peek() const;      // Mira el siguiente sin consumir
    char advance();         // Consume y retorna el carácter actual

    // Saltar espacios y comentarios
    void skipWhitespace();
    void skipComment();

    // Constructores de tokens específicos
    Token readString();
    Token readNumber();
    Token readIdentifierOrKeyword();

    // Mapea una palabra a su TokenType (keyword o IDENTIFIER)
    TokenType resolveKeyword(const std::string& word) const;
};