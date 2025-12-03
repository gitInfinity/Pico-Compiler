#include "../include/token.h"
#include <map>

std::string tokenTypeToString(TokenType type) {
    static const std::map<TokenType, std::string> tokenNames = {
        {TokenType::PROGRAM, "PROGRAM"},
        {TokenType::VAR, "VAR"},
        {TokenType::BEGIN, "BEGIN"},
        {TokenType::END, "END"},
        {TokenType::PROCEDURE, "PROCEDURE"},
        {TokenType::INTEGER, "INTEGER"},
        {TokenType::REAL, "REAL"},
        {TokenType::BOOLEAN, "BOOLEAN"},
        {TokenType::IF, "IF"},
        {TokenType::THEN, "THEN"},
        {TokenType::ELSE, "ELSE"},
        {TokenType::WHILE, "WHILE"},
        {TokenType::DO, "DO"},
        {TokenType::TRUE, "TRUE"},
        {TokenType::FALSE, "FALSE"},
        {TokenType::WRITELN, "WRITELN"},
        {TokenType::AND, "AND"},
        {TokenType::OR, "OR"},
        {TokenType::NOT, "NOT"},
        {TokenType::ASSIGN, ":="},
        {TokenType::PLUS, "+"},
        {TokenType::MINUS, "-"},
        {TokenType::MULTIPLY, "*"},
        {TokenType::DIVIDE, "/"},
        {TokenType::EQUAL, "="},
        {TokenType::NOT_EQUAL, "<>"},
        {TokenType::LESS, "<"},
        {TokenType::GREATER, ">"},
        {TokenType::LESS_EQUAL, "<="},
        {TokenType::GREATER_EQUAL, ">="},
        {TokenType::SEMICOLON, ";"},
        {TokenType::COLON, ":"},
        {TokenType::PERIOD, "."},
        {TokenType::LPAREN, "("},
        {TokenType::RPAREN, ")"},
        {TokenType::IDENTIFIER, "IDENTIFIER"},
        {TokenType::INT_LITERAL, "INT_LITERAL"},
        {TokenType::REAL_LITERAL, "REAL_LITERAL"},
        {TokenType::BOOL_LITERAL, "BOOL_LITERAL"},
        {TokenType::COMMENT_START, "(*"},
        {TokenType::COMMENT_END, "*)"},
        {TokenType::EOF_TOKEN, "EOF"},
        {TokenType::ERROR, "ERROR"}
    };
    
    auto it = tokenNames.find(type);
    return (it != tokenNames.end()) ? it->second : "UNKNOWN";
}

