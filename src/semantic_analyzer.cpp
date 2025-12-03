#include "../include/semantic_analyzer.h"
#include "../include/token.h"
#include <algorithm>

void SemanticAnalyzer::error(const std::string& message, int line, int column) {
    std::string errorMsg = "Semantic error at line " + std::to_string(line) +
                          ", column " + std::to_string(column) + ": " + message;
    errors.push_back(errorMsg);
}

void SemanticAnalyzer::warning(const std::string& message, int line, int column) {
    std::string warnMsg = "Warning at line " + std::to_string(line) +
                         ", column " + std::to_string(column) + ": " + message;
    warnings.push_back(warnMsg);
}

std::string SemanticAnalyzer::typeToString(DataType type) {
    switch (type) {
        case DataType::INTEGER: return "INTEGER";
        case DataType::REAL: return "REAL";
        case DataType::BOOLEAN: return "BOOLEAN";
        case DataType::VOID: return "VOID";
        default: return "UNKNOWN";
    }
}

DataType SemanticAnalyzer::inferType(ExpressionNode* expr) {
    if (auto* id = dynamic_cast<IdentifierNode*>(expr)) {
        auto it = variables.find(id->name);
        if (it != variables.end()) {
            return it->second;
        }
        return DataType::VOID; // Undefined variable
    } else if (auto* lit = dynamic_cast<LiteralNode*>(expr)) {
        return lit->inferredType;
    } else if (auto* bin = dynamic_cast<BinaryOpNode*>(expr)) {
        DataType leftType = inferType(bin->left.get());
        DataType rightType = inferType(bin->right.get());
        return getResultType(leftType, rightType, bin->op);
    } else if (auto* unary = dynamic_cast<UnaryOpNode*>(expr)) {
        DataType operandType = inferType(unary->operand.get());
        if (unary->op == TokenType::NOT) {
            if (operandType == DataType::BOOLEAN) {
                return DataType::BOOLEAN;
            }
            return DataType::VOID;
        } else if (unary->op == TokenType::MINUS) {
            if (operandType == DataType::INTEGER || operandType == DataType::REAL) {
                return operandType;
            }
            return DataType::VOID;
        }
    }
    return DataType::VOID;
}

bool SemanticAnalyzer::isCompatible(DataType left, DataType right, TokenType op) {
    // Comparison operators require compatible types
    if (op == TokenType::EQUAL || op == TokenType::NOT_EQUAL ||
        op == TokenType::LESS || op == TokenType::GREATER ||
        op == TokenType::LESS_EQUAL || op == TokenType::GREATER_EQUAL) {
        // Numeric comparisons
        if ((left == DataType::INTEGER || left == DataType::REAL) &&
            (right == DataType::INTEGER || right == DataType::REAL)) {
            return true;
        }
        // Boolean comparisons
        if (left == DataType::BOOLEAN && right == DataType::BOOLEAN) {
            return true;
        }
        return false;
    }
    
    // Arithmetic operators
    if (op == TokenType::PLUS || op == TokenType::MINUS ||
        op == TokenType::MULTIPLY || op == TokenType::DIVIDE) {
        return (left == DataType::INTEGER || left == DataType::REAL) &&
               (right == DataType::INTEGER || right == DataType::REAL);
    }
    
    // Logical operators
    if (op == TokenType::AND || op == TokenType::OR) {
        return left == DataType::BOOLEAN && right == DataType::BOOLEAN;
    }
    
    return false;
}

DataType SemanticAnalyzer::getResultType(DataType left, DataType right, TokenType op) {
    // Comparison operators return boolean
    if (op == TokenType::EQUAL || op == TokenType::NOT_EQUAL ||
        op == TokenType::LESS || op == TokenType::GREATER ||
        op == TokenType::LESS_EQUAL || op == TokenType::GREATER_EQUAL) {
        return DataType::BOOLEAN;
    }
    
    // Logical operators return boolean
    if (op == TokenType::AND || op == TokenType::OR || op == TokenType::NOT) {
        return DataType::BOOLEAN;
    }
    
    // Arithmetic operators
    if (op == TokenType::PLUS || op == TokenType::MINUS ||
        op == TokenType::MULTIPLY || op == TokenType::DIVIDE) {
        // If either operand is REAL, result is REAL
        if (left == DataType::REAL || right == DataType::REAL) {
            return DataType::REAL;
        }
        return DataType::INTEGER;
    }
    
    return DataType::VOID;
}

void SemanticAnalyzer::analyze(ProgramNode* program) {
    errors.clear();
    warnings.clear();
    variables.clear();
    procedures.clear();
    
    if (program) {
        program->accept(this);
    }
}

void SemanticAnalyzer::visit(ProgramNode* node) {
    // First, collect all variable declarations
    for (auto& decl : node->declarations) {
        decl->accept(this);
    }
    
    // Collect procedure names
    for (auto& proc : node->procedures) {
        procedures.insert(proc->name);
        // Note: Procedures have their own scope, but for simplicity,
        // we'll analyze them in the global scope
    }
    
    // Analyze procedures
    for (auto& proc : node->procedures) {
        proc->accept(this);
    }
    
    // Analyze main statements
    for (auto& stmt : node->statements) {
        stmt->accept(this);
    }
}

void SemanticAnalyzer::visit(VarDeclNode* node) {
    // Check for duplicate declarations
    if (variables.find(node->name) != variables.end()) {
        error("Variable '" + node->name + "' already declared", node->line, node->column);
    } else {
        variables[node->name] = node->type;
    }
}

void SemanticAnalyzer::visit(ProcedureNode* node) {
    // Analyze procedure statements
    for (auto& stmt : node->statements) {
        stmt->accept(this);
    }
}

void SemanticAnalyzer::visit(AssignNode* node) {
    // Check if variable is declared
    auto it = variables.find(node->varName);
    if (it == variables.end()) {
        error("Variable '" + node->varName + "' is not declared", node->line, node->column);
        return;
    }
    
    DataType varType = it->second;
    
    // Analyze expression
    node->expression->accept(this);
    DataType exprType = inferType(node->expression.get());
    
    // Check type compatibility
    if (exprType == DataType::VOID) {
        error("Invalid expression type for assignment to '" + node->varName + "'", node->line, node->column);
    } else if (varType == DataType::REAL && exprType == DataType::INTEGER) {
        // INTEGER can be assigned to REAL (implicit conversion)
        // This is allowed, so we just continue
    } else if (varType != exprType) {
        error("Type mismatch: cannot assign " + typeToString(exprType) +
              " to variable '" + node->varName + "' of type " + typeToString(varType),
              node->line, node->column);
    }
}

void SemanticAnalyzer::visit(IfNode* node) {
    // Condition must be boolean
    node->condition->accept(this);
    DataType condType = inferType(node->condition.get());
    
    if (condType != DataType::BOOLEAN) {
        error("IF condition must be of type BOOLEAN, found " + typeToString(condType),
              node->line, node->column);
    }
    
    // Analyze then and else branches
    if (node->thenStmt) {
        node->thenStmt->accept(this);
    }
    if (node->elseStmt) {
        node->elseStmt->accept(this);
    }
}

void SemanticAnalyzer::visit(WhileNode* node) {
    // Condition must be boolean
    node->condition->accept(this);
    DataType condType = inferType(node->condition.get());
    
    if (condType != DataType::BOOLEAN) {
        error("WHILE condition must be of type BOOLEAN, found " + typeToString(condType),
              node->line, node->column);
    }
    
    // Analyze statement
    if (node->statement) {
        node->statement->accept(this);
    }
}

void SemanticAnalyzer::visit(ProcedureCallNode* node) {
    // Check if procedure exists
    if (procedures.find(node->procName) == procedures.end()) {
        error("Procedure '" + node->procName + "' is not declared", node->line, node->column);
    }
}

void SemanticAnalyzer::visit(WritelnNode* node) {
    // Analyze expression (any type is allowed for output)
    node->expression->accept(this);
    DataType exprType = inferType(node->expression.get());
    
    if (exprType == DataType::VOID) {
        error("Invalid expression type in WRITELN", node->line, node->column);
    }
}

void SemanticAnalyzer::visit(CompoundStmtNode* node) {
    // Analyze all statements in the compound statement
    for (auto& stmt : node->statements) {
        stmt->accept(this);
    }
}

void SemanticAnalyzer::visit(BinaryOpNode* node) {
    // Analyze left and right operands
    node->left->accept(this);
    node->right->accept(this);
    
    DataType leftType = inferType(node->left.get());
    DataType rightType = inferType(node->right.get());
    
    // Check type compatibility
    if (leftType == DataType::VOID || rightType == DataType::VOID) {
        error("Invalid operand type in binary operation", node->line, node->column);
        return;
    }
    
    if (!isCompatible(leftType, rightType, node->op)) {
        error("Type mismatch in binary operation: " + typeToString(leftType) +
              " " + tokenTypeToString(node->op) + " " + typeToString(rightType),
              node->line, node->column);
    }
    
    // Set inferred type
    node->inferredType = getResultType(leftType, rightType, node->op);
}

void SemanticAnalyzer::visit(UnaryOpNode* node) {
    // Analyze operand
    node->operand->accept(this);
    
    DataType operandType = inferType(node->operand.get());
    
    if (operandType == DataType::VOID) {
        error("Invalid operand type in unary operation", node->line, node->column);
        return;
    }
    
    // Check type compatibility
    if (node->op == TokenType::NOT) {
        if (operandType != DataType::BOOLEAN) {
            error("NOT operator requires BOOLEAN operand, found " + typeToString(operandType),
                  node->line, node->column);
        } else {
            node->inferredType = DataType::BOOLEAN;
        }
    } else if (node->op == TokenType::MINUS) {
        if (operandType != DataType::INTEGER && operandType != DataType::REAL) {
            error("Unary minus requires numeric operand, found " + typeToString(operandType),
                  node->line, node->column);
        } else {
            node->inferredType = operandType;
        }
    }
}

void SemanticAnalyzer::visit(IdentifierNode* node) {
    // Check if variable is declared
    if (variables.find(node->name) == variables.end()) {
        error("Variable '" + node->name + "' is not declared", node->line, node->column);
        node->inferredType = DataType::VOID;
    } else {
        node->inferredType = variables[node->name];
    }
}

void SemanticAnalyzer::visit(LiteralNode* node) {
    // Type is already set in the node
    // No additional checks needed
}

bool SemanticAnalyzer::hasErrors() const {
    return !errors.empty();
}

const std::vector<std::string>& SemanticAnalyzer::getErrors() const {
    return errors;
}

const std::vector<std::string>& SemanticAnalyzer::getWarnings() const {
    return warnings;
}

