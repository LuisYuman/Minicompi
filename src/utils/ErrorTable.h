#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>

enum class ErrorType {
    LEXICAL,
    SYNTACTIC
};

struct CompilerError {
    ErrorType   type;
    std::string description;
    int         line;
    int         column;

    CompilerError(ErrorType type, std::string desc, int line, int col)
        : type(type), description(std::move(desc)), line(line), column(col) {}
};

class ErrorTable {
public:
    std::vector<CompilerError> errors;

    void addError(ErrorType type, const std::string& desc, int line, int col) {
        errors.emplace_back(type, desc, line, col);
    }

    bool hasErrors() const {
        return !errors.empty();
    }

    void print() const {
        if (errors.empty()) {
            std::cout << "No se encontraron errores.\n";
            return;
        }

        std::cout << "\n╔══════════════════════════════════════════════════════╗\n";
        std::cout <<   "║               TABLA DE ERRORES                      ║\n";
        std::cout <<   "╚══════════════════════════════════════════════════════╝\n";
        std::cout << std::left
                  << std::setw(12) << "TIPO"
                  << std::setw(8)  << "LÍNEA"
                  << std::setw(10) << "COLUMNA"
                  << "DESCRIPCIÓN\n";
        std::cout << std::string(60, '-') << "\n";

        for (const auto& err : errors) {
            std::string typeStr = (err.type == ErrorType::LEXICAL) ? "Léxico" : "Sintáctico";
            std::cout << std::left
                      << std::setw(12) << typeStr
                      << std::setw(8)  << err.line
                      << std::setw(10) << err.column
                      << err.description << "\n";
        }
    }
};