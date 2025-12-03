#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "ast.h"
#include <string>
#include <vector>
#include <map>
#include <set>

class SemanticAnalyzer : public ASTVisitor {
private:
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
    
    // Symbol table: variable name -> type
    std::map<std::string, DataType> variables;
    std::set<std::string> procedures;
    
    // Helper functions
    void error(const std::string& message, int line, int column);
    void warning(const std::string& message, int line, int column);
    DataType inferType(ExpressionNode* expr);
    bool isCompatible(DataType left, DataType right, TokenType op);
    DataType getResultType(DataType left, DataType right, TokenType op);
    std::string typeToString(DataType type);
    
    // Visitor implementations
    void visit(ProgramNode* node) override;
    void visit(VarDeclNode* node) override;
    void visit(ProcedureNode* node) override;
    void visit(AssignNode* node) override;
    void visit(IfNode* node) override;
    void visit(WhileNode* node) override;
    void visit(ProcedureCallNode* node) override;
    void visit(WritelnNode* node) override;
    void visit(CompoundStmtNode* node) override;
    void visit(BinaryOpNode* node) override;
    void visit(UnaryOpNode* node) override;
    void visit(IdentifierNode* node) override;
    void visit(LiteralNode* node) override;
    
public:
    void analyze(ProgramNode* program);
    bool hasErrors() const;
    const std::vector<std::string>& getErrors() const;
    const std::vector<std::string>& getWarnings() const;
};

#endif // SEMANTIC_ANALYZER_H

