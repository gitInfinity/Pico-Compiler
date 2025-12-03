#ifndef SCANNER_H
#define SCANNER_H

#include "token.h"
#include <string>
#include <fstream>
#include <memory>

class Scanner {
private:
    std::string source;
    size_t position;
    int line;
    int column;
    bool inComment;
    
    char currentChar() const;
    char peekChar() const;
    void advance();
    void skipWhitespace();
    void skipComment();
    bool isKeyword(const std::string& word) const;
    TokenType getKeywordType(const std::string& word) const;
    Token scanIdentifier();
    Token scanNumber();
    Token scanOperator();
    Token scanString();
    
public:
    Scanner(const std::string& src);
    Token getNextToken();
    void reset();
    bool hasMoreTokens() const;
};

#endif // SCANNER_H

