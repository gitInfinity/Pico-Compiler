#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "../include/parser.h"
#include "../include/semantic_analyzer.h"

std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return "";
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <source_file>" << std::endl;
        return 1;
    }
    
    std::string filename = argv[1];
    std::string source = readFile(filename);
    
    if (source.empty()) {
        return 1;
    }
    
    std::cout << "=== Pico Compiler ===" << std::endl;
    std::cout << "Compiling: " << filename << std::endl << std::endl;
    
    // Phase 1: Lexical Analysis (Scanner)
    std::cout << "Phase 1: Lexical Analysis..." << std::endl;
    // Scanner is used internally by parser
    
    // Phase 2: Syntax Analysis (Parser)
    std::cout << "Phase 2: Syntax Analysis..." << std::endl;
    Parser parser(source);
    auto ast = parser.parse();
    
    if (parser.hasErrors()) {
        std::cerr << "\nSyntax Errors:" << std::endl;
        for (const auto& error : parser.getErrors()) {
            std::cerr << "  " << error << std::endl;
        }
        return 1;
    }
    
    if (!ast) {
        std::cerr << "Error: Failed to parse program" << std::endl;
        return 1;
    }
    
    std::cout << "Syntax analysis completed successfully." << std::endl << std::endl;
    
    // Phase 3: Semantic Analysis
    std::cout << "Phase 3: Semantic Analysis..." << std::endl;
    SemanticAnalyzer analyzer;
    analyzer.analyze(ast.get());
    
    if (analyzer.hasErrors()) {
        std::cerr << "\nSemantic Errors:" << std::endl;
        for (const auto& error : analyzer.getErrors()) {
            std::cerr << "  " << error << std::endl;
        }
        return 1;
    }
    
    if (!analyzer.getWarnings().empty()) {
        std::cout << "\nWarnings:" << std::endl;
        for (const auto& warning : analyzer.getWarnings()) {
            std::cout << "  " << warning << std::endl;
        }
    }
    
    std::cout << "Semantic analysis completed successfully." << std::endl << std::endl;
    
    std::cout << "=== Compilation Successful ===" << std::endl;
    std::cout << "Program: " << ast->name << std::endl;
    std::cout << "Variables declared: " << ast->declarations.size() << std::endl;
    std::cout << "Procedures defined: " << ast->procedures.size() << std::endl;
    std::cout << "Statements: " << ast->statements.size() << std::endl;
    
    return 0;
}

