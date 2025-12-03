#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    // Keywords
    PROGRAM, VAR, BEGIN, END, PROCEDURE,
    INTEGER, REAL, BOOLEAN,
    IF, THEN, ELSE, WHILE, DO,
    TRUE, FALSE, WRITELN,
    AND, OR, NOT,
    
    // Operators
    ASSIGN,        // :=
    PLUS,          // +
    MINUS,         // -
    MULTIPLY,      // *
    DIVIDE,        // /
    EQUAL,         // =
    NOT_EQUAL,     // <>
    LESS,          // <
    GREATER,       // >
    LESS_EQUAL,    // <=
    GREATER_EQUAL, // >=
    
    // Delimiters
    SEMICOLON,     // ;
    COLON,         // :
    PERIOD,        // .
    LPAREN,        // (
    RPAREN,        // )
    
    // Literals
    IDENTIFIER,
    INT_LITERAL,
    REAL_LITERAL,
    BOOL_LITERAL,
    
    // Special
    COMMENT_START, // (*
    COMMENT_END,   // *)
    EOF_TOKEN,
    ERROR
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;
    
    Token(TokenType t = TokenType::EOF_TOKEN, const std::string& v = "", int l = 0, int c = 0)
        : type(t), value(v), line(l), column(c) {}
};

std::string tokenTypeToString(TokenType type);

#endif // TOKEN_H

