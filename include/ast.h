#ifndef AST_H
#define AST_H

#include "token.h"
#include <string>
#include <vector>
#include <memory>

enum class DataType {
    INTEGER,
    REAL,
    BOOLEAN,
    VOID
};

// Forward declarations
class ASTNode;
class ProgramNode;
class VarDeclNode;
class ProcedureNode;
class StatementNode;
class ExpressionNode;

// Base AST Node
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void accept(class ASTVisitor* visitor) = 0;
    int line;
    int column;
    
    ASTNode(int l = 0, int c = 0) : line(l), column(c) {}
};

// Program: PROGRAM id; VAR ... BEGIN ... END.
class ProgramNode : public ASTNode {
public:
    std::string name;
    std::vector<std::unique_ptr<VarDeclNode>> declarations;
    std::vector<std::unique_ptr<ProcedureNode>> procedures;
    std::vector<std::unique_ptr<StatementNode>> statements;
    
    ProgramNode(const std::string& n, int l = 0, int c = 0)
        : ASTNode(l, c), name(n) {}
    
    void accept(class ASTVisitor* visitor) override;
};

// Variable Declaration: name : TYPE;
class VarDeclNode : public ASTNode {
public:
    std::string name;
    DataType type;
    
    VarDeclNode(const std::string& n, DataType t, int l = 0, int c = 0)
        : ASTNode(l, c), name(n), type(t) {}
    
    void accept(class ASTVisitor* visitor) override;
};

// Procedure: PROCEDURE name; BEGIN ... END;
class ProcedureNode : public ASTNode {
public:
    std::string name;
    std::vector<std::unique_ptr<StatementNode>> statements;
    
    ProcedureNode(const std::string& n, int l = 0, int c = 0)
        : ASTNode(l, c), name(n) {}
    
    void accept(class ASTVisitor* visitor) override;
};

// Statements
class StatementNode : public ASTNode {
public:
    StatementNode(int l = 0, int c = 0) : ASTNode(l, c) {}
};

class AssignNode : public StatementNode {
public:
    std::string varName;
    std::unique_ptr<ExpressionNode> expression;
    
    AssignNode(const std::string& name, std::unique_ptr<ExpressionNode> expr, int l = 0, int c = 0)
        : StatementNode(l, c), varName(name), expression(std::move(expr)) {}
    
    void accept(class ASTVisitor* visitor) override;
};

class IfNode : public StatementNode {
public:
    std::unique_ptr<ExpressionNode> condition;
    std::unique_ptr<StatementNode> thenStmt;
    std::unique_ptr<StatementNode> elseStmt; // nullable
    
    IfNode(std::unique_ptr<ExpressionNode> cond,
           std::unique_ptr<StatementNode> thenS,
           std::unique_ptr<StatementNode> elseS = nullptr,
           int l = 0, int c = 0)
        : StatementNode(l, c), condition(std::move(cond)),
          thenStmt(std::move(thenS)), elseStmt(std::move(elseS)) {}
    
    void accept(class ASTVisitor* visitor) override;
};

class WhileNode : public StatementNode {
public:
    std::unique_ptr<ExpressionNode> condition;
    std::unique_ptr<StatementNode> statement;
    
    WhileNode(std::unique_ptr<ExpressionNode> cond,
              std::unique_ptr<StatementNode> stmt,
              int l = 0, int c = 0)
        : StatementNode(l, c), condition(std::move(cond)), statement(std::move(stmt)) {}
    
    void accept(class ASTVisitor* visitor) override;
};

class ProcedureCallNode : public StatementNode {
public:
    std::string procName;
    
    ProcedureCallNode(const std::string& name, int l = 0, int c = 0)
        : StatementNode(l, c), procName(name) {}
    
    void accept(class ASTVisitor* visitor) override;
};

class WritelnNode : public StatementNode {
public:
    std::unique_ptr<ExpressionNode> expression;
    
    WritelnNode(std::unique_ptr<ExpressionNode> expr, int l = 0, int c = 0)
        : StatementNode(l, c), expression(std::move(expr)) {}
    
    void accept(class ASTVisitor* visitor) override;
};

class CompoundStmtNode : public StatementNode {
public:
    std::vector<std::unique_ptr<StatementNode>> statements;
    
    CompoundStmtNode(int l = 0, int c = 0) : StatementNode(l, c) {}
    
    void accept(class ASTVisitor* visitor) override;
};

// Expressions
class ExpressionNode : public ASTNode {
public:
    DataType inferredType;
    
    ExpressionNode(int l = 0, int c = 0) : ASTNode(l, c), inferredType(DataType::VOID) {}
};

class BinaryOpNode : public ExpressionNode {
public:
    TokenType op;
    std::unique_ptr<ExpressionNode> left;
    std::unique_ptr<ExpressionNode> right;
    
    BinaryOpNode(TokenType o, std::unique_ptr<ExpressionNode> l, std::unique_ptr<ExpressionNode> r, int lno = 0, int col = 0)
        : ExpressionNode(lno, col), op(o), left(std::move(l)), right(std::move(r)) {}
    
    void accept(class ASTVisitor* visitor) override;
};

class UnaryOpNode : public ExpressionNode {
public:
    TokenType op;
    std::unique_ptr<ExpressionNode> operand;
    
    UnaryOpNode(TokenType o, std::unique_ptr<ExpressionNode> opnd, int l = 0, int c = 0)
        : ExpressionNode(l, c), op(o), operand(std::move(opnd)) {}
    
    void accept(class ASTVisitor* visitor) override;
};

class IdentifierNode : public ExpressionNode {
public:
    std::string name;
    
    IdentifierNode(const std::string& n, int l = 0, int c = 0)
        : ExpressionNode(l, c), name(n) {}
    
    void accept(class ASTVisitor* visitor) override;
};

class LiteralNode : public ExpressionNode {
public:
    std::string value;
    
    LiteralNode(const std::string& v, DataType t, int l = 0, int c = 0)
        : ExpressionNode(l, c), value(v) {
        inferredType = t;
    }
    
    void accept(class ASTVisitor* visitor) override;
};

// Visitor pattern for AST traversal
class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;
    virtual void visit(ProgramNode* node) = 0;
    virtual void visit(VarDeclNode* node) = 0;
    virtual void visit(ProcedureNode* node) = 0;
    virtual void visit(AssignNode* node) = 0;
    virtual void visit(IfNode* node) = 0;
    virtual void visit(WhileNode* node) = 0;
    virtual void visit(ProcedureCallNode* node) = 0;
    virtual void visit(WritelnNode* node) = 0;
    virtual void visit(CompoundStmtNode* node) = 0;
    virtual void visit(BinaryOpNode* node) = 0;
    virtual void visit(UnaryOpNode* node) = 0;
    virtual void visit(IdentifierNode* node) = 0;
    virtual void visit(LiteralNode* node) = 0;
};

#endif // AST_H

