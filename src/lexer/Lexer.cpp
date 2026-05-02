#include "Lexer.h"
#include <stdexcept>
#include <cctype>

// ─── Constructor ────────────────────────────────────────────────────────────
Lexer::Lexer(const std::string& source, ErrorTable& errorTable, SymbolTable& symbolTable)
    : source(source), pos(0), line(1), column(1),
      errorTable(errorTable), symbolTable(symbolTable) {}

// ─── Helpers de navegación ──────────────────────────────────────────────────
char Lexer::current() const {
    if (pos >= (int)source.size()) return '\0';
    return source[pos];
}

char Lexer::peek() const {
    if (pos + 1 >= (int)source.size()) return '\0';
    return source[pos + 1];
}

char Lexer::advance() {
    char c = source[pos++];
    if (c == '\n') { line++; column = 1; }
    else           { column++; }
    return c;
}

// ─── Saltar espacios en blanco ──────────────────────────────────────────────
void Lexer::skipWhitespace() {
    while (pos < (int)source.size() && std::isspace(current()))
        advance();
}

// ─── Saltar comentarios (~~ hasta fin de línea) ──────────────────────────────
void Lexer::skipComment() {
    // Consume hasta el final de la línea
    while (pos < (int)source.size() && current() != '\n')
        advance();
}

// ─── Leer cadena de texto ────────────────────────────────────────────────────
Token Lexer::readString() {
    int startLine = line, startCol = column;
    advance(); // consume la comilla inicial "
    std::string value;

    while (pos < (int)source.size() && current() != '"') {
        if (current() == '\n') {
            errorTable.addError(ErrorType::LEXICAL,
                "Cadena de texto no cerrada", startLine, startCol);
            return Token(TokenType::UNKNOWN, value, startLine, startCol);
        }
        value += advance();
    }

    if (current() != '"') {
        errorTable.addError(ErrorType::LEXICAL,
            "Cadena de texto no cerrada al final del archivo", startLine, startCol);
        return Token(TokenType::UNKNOWN, value, startLine, startCol);
    }

    advance(); // consume la comilla final "
    return Token(TokenType::STRING_LITERAL, value, startLine, startCol);
}

// ─── Leer número (entero o decimal) ─────────────────────────────────────────
Token Lexer::readNumber() {
    int startLine = line, startCol = column;
    std::string value;
    bool isFloat = false;

    while (pos < (int)source.size() && std::isdigit(current()))
        value += advance();

    // Detectar parte decimal
    if (current() == '.' && std::isdigit(peek())) {
        isFloat = true;
        value += advance(); // consume el punto
        while (pos < (int)source.size() && std::isdigit(current()))
            value += advance();
    }

    TokenType type = isFloat ? TokenType::FLOAT_LITERAL : TokenType::INTEGER_LITERAL;
    return Token(type, value, startLine, startCol);
}

// ─── Leer identificador o palabra reservada ──────────────────────────────────
Token Lexer::readIdentifierOrKeyword() {
    int startLine = line, startCol = column;
    std::string value;

    while (pos < (int)source.size() && (std::isalnum(current()) || current() == '_'))
        value += advance();

    TokenType type = resolveKeyword(value);

    // Si es un identificador, lo registramos en la tabla de símbolos
    if (type == TokenType::IDENTIFIER) {
        if (!symbolTable.exists(value))
            symbolTable.addSymbol(value, "unknown", "", startLine, startCol);
    }

    return Token(type, value, startLine, startCol);
}

// ─── Mapear palabra a keyword ────────────────────────────────────────────────
TokenType Lexer::resolveKeyword(const std::string& word) const {
    if (word == "grimoire") return TokenType::GRIMOIRE;
    if (word == "rune")     return TokenType::RUNE;
    if (word == "stone")    return TokenType::STONE;
    if (word == "ember")    return TokenType::EMBER;
    if (word == "scroll")   return TokenType::SCROLL;
    if (word == "truth")    return TokenType::TRUTH;
    if (word == "light")    return TokenType::LIGHT;
    if (word == "shadow")   return TokenType::SHADOW;
    if (word == "ifcast")   return TokenType::IFCAST;
    if (word == "elsewise") return TokenType::ELSEWISE;
    if (word == "ritual")   return TokenType::RITUAL;
    if (word == "invoke")   return TokenType::INVOKE;
    if (word == "yield")    return TokenType::YIELD;
    if (word == "void")     return TokenType::VOID;
    if (word == "forged")   return TokenType::FORGED;
    if (word == "channel")  return TokenType::CHANNEL;
    return TokenType::IDENTIFIER;
}

// ─── Tokenizar todo el source ────────────────────────────────────────────────
std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (pos < (int)source.size()) {
        skipWhitespace();
        if (pos >= (int)source.size()) break;

        int startLine = line;
        int startCol  = column;
        char c = current();

        // Comentario ~~
        if (c == '~' && peek() == '~') {
            advance(); advance();
            skipComment();
            continue;
        }

        // Cadena de texto
        if (c == '"') {
            tokens.push_back(readString());
            continue;
        }

        // Número
        if (std::isdigit(c)) {
            tokens.push_back(readNumber());
            continue;
        }

        // Identificador o keyword
        if (std::isalpha(c) || c == '_') {
            tokens.push_back(readIdentifierOrKeyword());
            continue;
        }

        // Operadores y delimitadores
        switch (c) {
            case '+': advance(); tokens.emplace_back(TokenType::PLUS,     "+", startLine, startCol); break;
            case '-': advance(); tokens.emplace_back(TokenType::MINUS,    "-", startLine, startCol); break;
            case '*': advance(); tokens.emplace_back(TokenType::MULTIPLY, "*", startLine, startCol); break;
            case '/': advance(); tokens.emplace_back(TokenType::DIVIDE,   "/", startLine, startCol); break;
            case '(': advance(); tokens.emplace_back(TokenType::LPAREN,   "(", startLine, startCol); break;
            case ')': advance(); tokens.emplace_back(TokenType::RPAREN,   ")", startLine, startCol); break;
            case '{': advance(); tokens.emplace_back(TokenType::LBRACE,   "{", startLine, startCol); break;
            case '}': advance(); tokens.emplace_back(TokenType::RBRACE,   "}", startLine, startCol); break;
            case ';': advance(); tokens.emplace_back(TokenType::SEMICOLON,";", startLine, startCol); break;
            case ',': advance(); tokens.emplace_back(TokenType::COMMA,    ",", startLine, startCol); break;

            case ':':
                advance();
                if (current() == '=') {
                    advance();
                    tokens.emplace_back(TokenType::ASSIGN, ":=", startLine, startCol);
                } else {
                    errorTable.addError(ErrorType::LEXICAL,
                        "Se esperaba '=' después de ':'", startLine, startCol);
                    tokens.emplace_back(TokenType::UNKNOWN, ":", startLine, startCol);
                }
                break;

            case '=':
                advance();
                if (current() == '=') {
                    advance();
                    tokens.emplace_back(TokenType::EQUAL, "==", startLine, startCol);
                } else {
                    errorTable.addError(ErrorType::LEXICAL,
                        "Operador '=' inválido, use '==' para comparar o ':=' para asignar",
                        startLine, startCol);
                    tokens.emplace_back(TokenType::UNKNOWN, "=", startLine, startCol);
                }
                break;

            case '!':
                advance();
                if (current() == '=') {
                    advance();
                    tokens.emplace_back(TokenType::NOT_EQUAL, "!=", startLine, startCol);
                } else {
                    tokens.emplace_back(TokenType::NOT, "!", startLine, startCol);
                }
                break;

            case '<':
                advance();
                if (current() == '=') {
                    advance();
                    tokens.emplace_back(TokenType::LESS_EQUAL, "<=", startLine, startCol);
                } else {
                    tokens.emplace_back(TokenType::LESS, "<", startLine, startCol);
                }
                break;

            case '>':
                advance();
                if (current() == '=') {
                    advance();
                    tokens.emplace_back(TokenType::GREATER_EQUAL, ">=", startLine, startCol);
                } else {
                    tokens.emplace_back(TokenType::GREATER, ">", startLine, startCol);
                }
                break;

            case '&':
                advance();
                if (current() == '&') {
                    advance();
                    tokens.emplace_back(TokenType::AND, "&&", startLine, startCol);
                } else {
                    errorTable.addError(ErrorType::LEXICAL,
                        "Carácter '&' inválido, use '&&' para AND lógico",
                        startLine, startCol);
                    tokens.emplace_back(TokenType::UNKNOWN, "&", startLine, startCol);
                }
                break;

            case '|':
                advance();
                if (current() == '|') {
                    advance();
                    tokens.emplace_back(TokenType::OR, "||", startLine, startCol);
                } else {
                    errorTable.addError(ErrorType::LEXICAL,
                        "Carácter '|' inválido, use '||' para OR lógico",
                        startLine, startCol);
                    tokens.emplace_back(TokenType::UNKNOWN, "|", startLine, startCol);
                }
                break;

            default:
                // Carácter completamente desconocido
                errorTable.addError(ErrorType::LEXICAL,
                    "Carácter no permitido: '" + std::string(1, c) + "'",
                    startLine, startCol);
                tokens.emplace_back(TokenType::UNKNOWN, std::string(1, c), startLine, startCol);
                advance();
                break;
        }
    }

    tokens.emplace_back(TokenType::END_OF_FILE, "EOF", line, column);
    return tokens;
}