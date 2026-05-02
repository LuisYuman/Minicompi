#pragma once
#include <string>

// Todos los tipos de token que RuneScript reconoce
enum class TokenType {
    // Palabras reservadas
    GRIMOIRE, RUNE, STONE, EMBER, SCROLL, TRUTH,
    LIGHT, SHADOW, IFCAST, ELSEWISE, RITUAL,
    INVOKE, YIELD, VOID, FORGED, CHANNEL,

    // Tipos literales
    INTEGER_LITERAL,   // 42
    FLOAT_LITERAL,     // 3.14
    STRING_LITERAL,    // "hola"
    BOOL_LITERAL,      // light / shadow (valor)

    // Identificadores
    IDENTIFIER,        // vida, contador, nombre...

    // Operadores aritméticos
    PLUS,              // +
    MINUS,             // -
    MULTIPLY,          // *
    DIVIDE,            // /

    // Operadores de comparación
    EQUAL,             // ==
    NOT_EQUAL,         // !=
    LESS,              // 
    GREATER,           // >
    LESS_EQUAL,        // <=
    GREATER_EQUAL,     // >=

    // Operadores lógicos
    AND,               // &&
    OR,                // ||
    NOT,               // !

    // Asignación
    ASSIGN,            // :=

    // Delimitadores
    LPAREN,            // (
    RPAREN,            // )
    LBRACE,            // {
    RBRACE,            // }
    SEMICOLON,         // ;
    COMMA,             // ,

    // Especiales
    END_OF_FILE,
    UNKNOWN            // Token inválido (error léxico)
};

// Estructura que representa un token
struct Token {
    TokenType   type;
    std::string value;    // El texto exacto del token
    int         line;     // Línea donde aparece
    int         column;   // Columna donde aparece

    Token(TokenType type, std::string value, int line, int column)
        : type(type), value(std::move(value)), line(line), column(column) {}
};