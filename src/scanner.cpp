#include "../include/scanner.h"
#include <cctype>
#include <map>
#include <algorithm>

Scanner::Scanner(const std::string& src)
    : source(src), position(0), line(1), column(1), inComment(false) {}

char Scanner::currentChar() const {
    if (position >= source.length()) {
        return '\0';
    }
    return source[position];
}

char Scanner::peekChar() const {
    if (position + 1 >= source.length()) {
        return '\0';
    }
    return source[position + 1];
}

void Scanner::advance() {
    if (position < source.length()) {
        if (currentChar() == '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
        position++;
    }
}

void Scanner::skipWhitespace() {
    while (position < source.length() && std::isspace(currentChar())) {
        advance();
    }
}

void Scanner::skipComment() {
    if (currentChar() == '(' && peekChar() == '*') {
        advance(); // skip '('
        advance(); // skip '*'
        inComment = true;
        
        while (position < source.length()) {
            if (currentChar() == '*' && peekChar() == ')') {
                advance(); // skip '*'
                advance(); // skip ')'
                inComment = false;
                break;
            }
            advance();
        }
        
        if (inComment) {
            // Unclosed comment
            inComment = false;
        }
    }
}

bool Scanner::isKeyword(const std::string& word) const {
    static const std::map<std::string, TokenType> keywords = {
        {"PROGRAM", TokenType::PROGRAM},
        {"VAR", TokenType::VAR},
        {"BEGIN", TokenType::BEGIN},
        {"END", TokenType::END},
        {"PROCEDURE", TokenType::PROCEDURE},
        {"INTEGER", TokenType::INTEGER},
        {"REAL", TokenType::REAL},
        {"BOOLEAN", TokenType::BOOLEAN},
        {"IF", TokenType::IF},
        {"THEN", TokenType::THEN},
        {"ELSE", TokenType::ELSE},
        {"WHILE", TokenType::WHILE},
        {"DO", TokenType::DO},
        {"TRUE", TokenType::TRUE},
        {"FALSE", TokenType::FALSE},
        {"WRITELN", TokenType::WRITELN},
        {"AND", TokenType::AND},
        {"OR", TokenType::OR},
        {"NOT", TokenType::NOT}
    };
    
    std::string upper = word;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    return keywords.find(upper) != keywords.end();
}

TokenType Scanner::getKeywordType(const std::string& word) const {
    static const std::map<std::string, TokenType> keywords = {
        {"PROGRAM", TokenType::PROGRAM},
        {"VAR", TokenType::VAR},
        {"BEGIN", TokenType::BEGIN},
        {"END", TokenType::END},
        {"PROCEDURE", TokenType::PROCEDURE},
        {"INTEGER", TokenType::INTEGER},
        {"REAL", TokenType::REAL},
        {"BOOLEAN", TokenType::BOOLEAN},
        {"IF", TokenType::IF},
        {"THEN", TokenType::THEN},
        {"ELSE", TokenType::ELSE},
        {"WHILE", TokenType::WHILE},
        {"DO", TokenType::DO},
        {"TRUE", TokenType::TRUE},
        {"FALSE", TokenType::FALSE},
        {"WRITELN", TokenType::WRITELN},
        {"AND", TokenType::AND},
        {"OR", TokenType::OR},
        {"NOT", TokenType::NOT}
    };
    
    std::string upper = word;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    auto it = keywords.find(upper);
    return (it != keywords.end()) ? it->second : TokenType::IDENTIFIER;
}

Token Scanner::scanIdentifier() {
    int startLine = line;
    int startCol = column;
    std::string value;
    
    while (position < source.length() && 
           (std::isalnum(currentChar()) || currentChar() == '_')) {
        value += currentChar();
        advance();
    }
    
    TokenType type = isKeyword(value) ? getKeywordType(value) : TokenType::IDENTIFIER;
    
    // Handle boolean literals
    std::string upper = value;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    if (upper == "TRUE" || upper == "FALSE") {
        type = TokenType::BOOL_LITERAL;
    }
    
    return Token(type, value, startLine, startCol);
}

Token Scanner::scanNumber() {
    int startLine = line;
    int startCol = column;
    std::string value;
    bool hasDecimal = false;
    
    while (position < source.length() && 
           (std::isdigit(currentChar()) || currentChar() == '.')) {
        if (currentChar() == '.') {
            if (hasDecimal) break; // Already has decimal point
            hasDecimal = true;
        }
        value += currentChar();
        advance();
    }
    
    TokenType type = hasDecimal ? TokenType::REAL_LITERAL : TokenType::INT_LITERAL;
    return Token(type, value, startLine, startCol);
}

Token Scanner::scanOperator() {
    int startLine = line;
    int startCol = column;
    char ch = currentChar();
    advance();
    
    switch (ch) {
        case ':':
            if (currentChar() == '=') {
                advance();
                return Token(TokenType::ASSIGN, ":=", startLine, startCol);
            }
            return Token(TokenType::COLON, ":", startLine, startCol);
            
        case '=':
            return Token(TokenType::EQUAL, "=", startLine, startCol);
            
        case '<':
            if (currentChar() == '>') {
                advance();
                return Token(TokenType::NOT_EQUAL, "<>", startLine, startCol);
            } else if (currentChar() == '=') {
                advance();
                return Token(TokenType::LESS_EQUAL, "<=", startLine, startCol);
            }
            return Token(TokenType::LESS, "<", startLine, startCol);
            
        case '>':
            if (currentChar() == '=') {
                advance();
                return Token(TokenType::GREATER_EQUAL, ">=", startLine, startCol);
            }
            return Token(TokenType::GREATER, ">", startLine, startCol);
            
        case '+':
            return Token(TokenType::PLUS, "+", startLine, startCol);
            
        case '-':
            return Token(TokenType::MINUS, "-", startLine, startCol);
            
        case '*':
            return Token(TokenType::MULTIPLY, "*", startLine, startCol);
            
        case '/':
            return Token(TokenType::DIVIDE, "/", startLine, startCol);
            
        case ';':
            return Token(TokenType::SEMICOLON, ";", startLine, startCol);
            
        case '.':
            return Token(TokenType::PERIOD, ".", startLine, startCol);
            
        case '(':
            return Token(TokenType::LPAREN, "(", startLine, startCol);
            
        case ')':
            return Token(TokenType::RPAREN, ")", startLine, startCol);
            
        default:
            return Token(TokenType::ERROR, std::string(1, ch), startLine, startCol);
    }
}

Token Scanner::getNextToken() {
    while (position < source.length()) {
        skipWhitespace();
        
        if (position >= source.length()) {
            break;
        }
        
        // Check for comments
        if (currentChar() == '(' && peekChar() == '*') {
            skipComment();
            continue;
        }
        
        // Skip newlines (they're already handled by skipWhitespace, but double-check)
        if (currentChar() == '\n' || currentChar() == '\r') {
            advance();
            continue;
        }
        
        char ch = currentChar();
        
        if (std::isalpha(ch) || ch == '_') {
            return scanIdentifier();
        } else if (std::isdigit(ch)) {
            return scanNumber();
        } else {
            return scanOperator();
        }
    }
    
    return Token(TokenType::EOF_TOKEN, "", line, column);
}

void Scanner::reset() {
    position = 0;
    line = 1;
    column = 1;
    inComment = false;
}

bool Scanner::hasMoreTokens() const {
    return position < source.length();
}

