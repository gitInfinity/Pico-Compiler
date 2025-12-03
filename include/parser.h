#ifndef PARSER_H
#define PARSER_H

#include "scanner.h"
#include "ast.h"
#include <memory>
#include <vector>

class Parser {
private:
    Scanner scanner;
    Token currentToken;
    std::vector<std::string> errors;
    
    void advance();
    void match(TokenType expected);
    bool check(TokenType type) const;
    void error(const std::string& message);
    
    // Grammar rules
    std::unique_ptr<ProgramNode> parseProgram();
    std::vector<std::unique_ptr<VarDeclNode>> parseVarBlock();
    std::unique_ptr<VarDeclNode> parseVarDecl();
    DataType parseType();
    std::vector<std::unique_ptr<ProcedureNode>> parseProcedures();
    std::unique_ptr<ProcedureNode> parseProcedure();
    std::vector<std::unique_ptr<StatementNode>> parseStatementList();
    std::unique_ptr<StatementNode> parseStatement();
    std::unique_ptr<StatementNode> parseCompoundStatement();
    std::unique_ptr<StatementNode> parseAssign();
    std::unique_ptr<StatementNode> parseIf();
    std::unique_ptr<StatementNode> parseWhile();
    std::unique_ptr<StatementNode> parseProcedureCall();
    std::unique_ptr<StatementNode> parseWriteln();
    std::unique_ptr<ExpressionNode> parseExpression();
    std::unique_ptr<ExpressionNode> parseSimpleExpression();
    std::unique_ptr<ExpressionNode> parseTerm();
    std::unique_ptr<ExpressionNode> parseFactor();
    
public:
    Parser(const std::string& source);
    std::unique_ptr<ProgramNode> parse();
    bool hasErrors() const;
    const std::vector<std::string>& getErrors() const;
};

#endif // PARSER_H

