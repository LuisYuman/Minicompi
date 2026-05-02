#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>

struct Symbol {
    std::string name;
    std::string type;    // stone, ember, scroll, truth
    std::string value;
    int         line;
    int         column;

    Symbol(std::string name, std::string type, std::string value, int line, int col)
        : name(std::move(name)), type(std::move(type)),
          value(std::move(value)), line(line), column(col) {}
};

class SymbolTable {
public:
    std::vector<Symbol> symbols;

    void addSymbol(const std::string& name, const std::string& type,
                   const std::string& value, int line, int col) {
        symbols.emplace_back(name, type, value, line, col);
    }

    bool exists(const std::string& name) const {
        for (const auto& s : symbols)
            if (s.name == name) return true;
        return false;
    }

    void print() const {
        if (symbols.empty()) {
            std::cout << "Tabla de símbolos vacía.\n";
            return;
        }

        std::cout << "\n╔══════════════════════════════════════════════════════╗\n";
        std::cout <<   "║              TABLA DE SÍMBOLOS                      ║\n";
        std::cout <<   "╚══════════════════════════════════════════════════════╝\n";
        std::cout << std::left
                  << std::setw(16) << "NOMBRE"
                  << std::setw(10) << "TIPO"
                  << std::setw(16) << "VALOR"
                  << std::setw(8)  << "LÍNEA"
                  << "COLUMNA\n";
        std::cout << std::string(60, '-') << "\n";

        for (const auto& s : symbols) {
            std::cout << std::left
                      << std::setw(16) << s.name
                      << std::setw(10) << s.type
                      << std::setw(16) << s.value
                      << std::setw(8)  << s.line
                      << s.column << "\n";
        }
    }
};