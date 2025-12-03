#include "../include/ast.h"

// ProgramNode
void ProgramNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// VarDeclNode
void VarDeclNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// ProcedureNode
void ProcedureNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// AssignNode
void AssignNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// IfNode
void IfNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// WhileNode
void WhileNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// ProcedureCallNode
void ProcedureCallNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// WritelnNode
void WritelnNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// BinaryOpNode
void BinaryOpNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// UnaryOpNode
void UnaryOpNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// IdentifierNode
void IdentifierNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// LiteralNode
void LiteralNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// CompoundStmtNode
void CompoundStmtNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

