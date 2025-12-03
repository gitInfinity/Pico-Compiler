#include "../include/parser.h"
#include <algorithm>
#include <cctype>

Parser::Parser(const std::string& source) : scanner(source) {
    currentToken = scanner.getNextToken();
}

void Parser::advance() {
    currentToken = scanner.getNextToken();
}

void Parser::match(TokenType expected) {
    if (check(expected)) {
        advance();
    } else {
        error("Expected " + tokenTypeToString(expected) + " but found " + tokenTypeToString(currentToken.type));
    }
}

bool Parser::check(TokenType type) const {
    return currentToken.type == type;
}

void Parser::error(const std::string& message) {
    std::string errorMsg = "Parse error at line " + std::to_string(currentToken.line) +
                          ", column " + std::to_string(currentToken.column) + ": " + message;
    errors.push_back(errorMsg);
}

std::unique_ptr<ProgramNode> Parser::parse() {
    errors.clear();
    try {
        return parseProgram();
    } catch (...) {
        if (errors.empty()) {
            error("Unexpected parsing error");
        }
        return nullptr;
    }
}

std::unique_ptr<ProgramNode> Parser::parseProgram() {
    // PROGRAM id; VAR ... BEGIN ... END.
    match(TokenType::PROGRAM);
    
    if (!check(TokenType::IDENTIFIER)) {
        error("Expected program name");
        return nullptr;
    }
    std::string progName = currentToken.value;
    advance();
    
    match(TokenType::SEMICOLON);
    
    // Parse VAR block
    std::vector<std::unique_ptr<VarDeclNode>> declarations;
    if (check(TokenType::VAR)) {
        declarations = parseVarBlock();
    }
    
    // Parse procedures (optional)
    std::vector<std::unique_ptr<ProcedureNode>> procedures;
    while (check(TokenType::PROCEDURE)) {
        procedures.push_back(parseProcedure());
    }
    
    // Parse BEGIN ... END.
    match(TokenType::BEGIN);
    auto statements = parseStatementList();
    match(TokenType::END);
    match(TokenType::PERIOD);
    
    auto program = std::make_unique<ProgramNode>(progName);
    program->declarations = std::move(declarations);
    program->procedures = std::move(procedures);
    program->statements = std::move(statements);
    
    return program;
}

std::vector<std::unique_ptr<VarDeclNode>> Parser::parseVarBlock() {
    std::vector<std::unique_ptr<VarDeclNode>> declarations;
    match(TokenType::VAR);
    
    while (check(TokenType::IDENTIFIER)) {
        declarations.push_back(parseVarDecl());
    }
    
    return declarations;
}

std::unique_ptr<VarDeclNode> Parser::parseVarDecl() {
    if (!check(TokenType::IDENTIFIER)) {
        error("Expected variable name");
        return nullptr;
    }
    
    std::string varName = currentToken.value;
    int line = currentToken.line;
    int col = currentToken.column;
    advance();
    
    match(TokenType::COLON);
    DataType type = parseType();
    match(TokenType::SEMICOLON);
    
    return std::make_unique<VarDeclNode>(varName, type, line, col);
}

DataType Parser::parseType() {
    if (check(TokenType::INTEGER)) {
        advance();
        return DataType::INTEGER;
    } else if (check(TokenType::REAL)) {
        advance();
        return DataType::REAL;
    } else if (check(TokenType::BOOLEAN)) {
        advance();
        return DataType::BOOLEAN;
    } else {
        error("Expected type (INTEGER, REAL, or BOOLEAN)");
        return DataType::INTEGER; // Default fallback
    }
}

std::vector<std::unique_ptr<ProcedureNode>> Parser::parseProcedures() {
    std::vector<std::unique_ptr<ProcedureNode>> procedures;
    while (check(TokenType::PROCEDURE)) {
        procedures.push_back(parseProcedure());
    }
    return procedures;
}

std::unique_ptr<ProcedureNode> Parser::parseProcedure() {
    match(TokenType::PROCEDURE);
    
    if (!check(TokenType::IDENTIFIER)) {
        error("Expected procedure name");
        return nullptr;
    }
    
    std::string procName = currentToken.value;
    int line = currentToken.line;
    int col = currentToken.column;
    advance();
    
    match(TokenType::SEMICOLON);
    match(TokenType::BEGIN);
    
    auto statements = parseStatementList();
    
    match(TokenType::END);
    match(TokenType::SEMICOLON);
    
    auto proc = std::make_unique<ProcedureNode>(procName, line, col);
    proc->statements = std::move(statements);
    return proc;
}

std::vector<std::unique_ptr<StatementNode>> Parser::parseStatementList() {
    std::vector<std::unique_ptr<StatementNode>> statements;
    
    while (!check(TokenType::END) && !check(TokenType::EOF_TOKEN)) {
        statements.push_back(parseStatement());
        if (check(TokenType::SEMICOLON)) {
            advance();
        } else if (!check(TokenType::END)) {
            error("Expected semicolon or END");
            break;
        }
    }
    
    return statements;
}

std::unique_ptr<StatementNode> Parser::parseStatement() {
    if (check(TokenType::BEGIN)) {
        return parseCompoundStatement();
    } else if (check(TokenType::IDENTIFIER)) {
        // Could be assignment or procedure call
        // Look ahead to determine
        std::string name = currentToken.value;
        int line = currentToken.line;
        int col = currentToken.column;
        advance();
        
        if (check(TokenType::ASSIGN)) {
            advance();
            auto expr = parseExpression();
            return std::make_unique<AssignNode>(name, std::move(expr), line, col);
        } else {
            // Procedure call (no parameters in Pico)
            return std::make_unique<ProcedureCallNode>(name, line, col);
        }
    } else if (check(TokenType::IF)) {
        return parseIf();
    } else if (check(TokenType::WHILE)) {
        return parseWhile();
    } else if (check(TokenType::WRITELN)) {
        return parseWriteln();
    } else {
        error("Unexpected token in statement");
        return nullptr;
    }
}

std::unique_ptr<StatementNode> Parser::parseCompoundStatement() {
    int line = currentToken.line;
    int col = currentToken.column;
    match(TokenType::BEGIN);
    
    auto statements = parseStatementList();
    
    match(TokenType::END);
    
    auto compound = std::make_unique<CompoundStmtNode>(line, col);
    compound->statements = std::move(statements);
    return compound;
}

std::unique_ptr<StatementNode> Parser::parseIf() {
    int line = currentToken.line;
    int col = currentToken.column;
    match(TokenType::IF);
    
    auto condition = parseExpression();
    match(TokenType::THEN);
    auto thenStmt = parseStatement();
    
    std::unique_ptr<StatementNode> elseStmt = nullptr;
    if (check(TokenType::ELSE)) {
        advance();
        elseStmt = parseStatement();
    }
    
    return std::make_unique<IfNode>(std::move(condition), std::move(thenStmt), std::move(elseStmt), line, col);
}

std::unique_ptr<StatementNode> Parser::parseWhile() {
    int line = currentToken.line;
    int col = currentToken.column;
    match(TokenType::WHILE);
    
    auto condition = parseExpression();
    match(TokenType::DO);
    auto stmt = parseStatement();
    
    return std::make_unique<WhileNode>(std::move(condition), std::move(stmt), line, col);
}

std::unique_ptr<StatementNode> Parser::parseProcedureCall() {
    if (!check(TokenType::IDENTIFIER)) {
        error("Expected procedure name");
        return nullptr;
    }
    
    std::string name = currentToken.value;
    int line = currentToken.line;
    int col = currentToken.column;
    advance();
    
    return std::make_unique<ProcedureCallNode>(name, line, col);
}

std::unique_ptr<StatementNode> Parser::parseWriteln() {
    int line = currentToken.line;
    int col = currentToken.column;
    match(TokenType::WRITELN);
    match(TokenType::LPAREN);
    
    auto expr = parseExpression();
    
    match(TokenType::RPAREN);
    
    return std::make_unique<WritelnNode>(std::move(expr), line, col);
}

std::unique_ptr<ExpressionNode> Parser::parseExpression() {
    // expression -> simple_expression [ ( = | <> | < | > | <= | >= ) simple_expression ]
    auto left = parseSimpleExpression();
    
    if (check(TokenType::EQUAL) || check(TokenType::NOT_EQUAL) ||
        check(TokenType::LESS) || check(TokenType::GREATER) ||
        check(TokenType::LESS_EQUAL) || check(TokenType::GREATER_EQUAL)) {
        TokenType op = currentToken.type;
        int line = currentToken.line;
        int col = currentToken.column;
        advance();
        auto right = parseSimpleExpression();
        return std::make_unique<BinaryOpNode>(op, std::move(left), std::move(right), line, col);
    }
    
    return left;
}

std::unique_ptr<ExpressionNode> Parser::parseSimpleExpression() {
    // simple_expression -> term { ( + | - | OR ) term }
    auto left = parseTerm();
    
    while (check(TokenType::PLUS) || check(TokenType::MINUS) || check(TokenType::OR)) {
        TokenType op = currentToken.type;
        int line = currentToken.line;
        int col = currentToken.column;
        advance();
        auto right = parseTerm();
        left = std::make_unique<BinaryOpNode>(op, std::move(left), std::move(right), line, col);
    }
    
    return left;
}

std::unique_ptr<ExpressionNode> Parser::parseTerm() {
    // term -> factor { ( * | / | AND ) factor }
    auto left = parseFactor();
    
    while (check(TokenType::MULTIPLY) || check(TokenType::DIVIDE) || check(TokenType::AND)) {
        TokenType op = currentToken.type;
        int line = currentToken.line;
        int col = currentToken.column;
        advance();
        auto right = parseFactor();
        left = std::make_unique<BinaryOpNode>(op, std::move(left), std::move(right), line, col);
    }
    
    return left;
}

std::unique_ptr<ExpressionNode> Parser::parseFactor() {
    int line = currentToken.line;
    int col = currentToken.column;
    
    if (check(TokenType::LPAREN)) {
        advance();
        auto expr = parseExpression();
        match(TokenType::RPAREN);
        return expr;
    } else if (check(TokenType::NOT) || check(TokenType::MINUS)) {
        TokenType op = currentToken.type;
        advance();
        auto operand = parseFactor();
        return std::make_unique<UnaryOpNode>(op, std::move(operand), line, col);
    } else if (check(TokenType::IDENTIFIER)) {
        std::string name = currentToken.value;
        advance();
        return std::make_unique<IdentifierNode>(name, line, col);
    } else if (check(TokenType::INT_LITERAL)) {
        std::string value = currentToken.value;
        advance();
        return std::make_unique<LiteralNode>(value, DataType::INTEGER, line, col);
    } else if (check(TokenType::REAL_LITERAL)) {
        std::string value = currentToken.value;
        advance();
        return std::make_unique<LiteralNode>(value, DataType::REAL, line, col);
    } else if (check(TokenType::BOOL_LITERAL) || check(TokenType::TRUE) || check(TokenType::FALSE)) {
        std::string value = currentToken.value;
        advance();
        return std::make_unique<LiteralNode>(value, DataType::BOOLEAN, line, col);
    } else {
        error("Unexpected token in factor");
        return nullptr;
    }
}

bool Parser::hasErrors() const {
    return !errors.empty();
}

const std::vector<std::string>& Parser::getErrors() const {
    return errors;
}

