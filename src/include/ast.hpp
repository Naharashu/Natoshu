#ifndef AST_H
#define AST_H

#include <memory>
#include <string>
#include <utility>
struct generator;

#include <cstdint>
#include "lexer.hpp"

enum class ast_type : uint8_t {
    NONE,
    JUSTNODE,
    BINARY,
    DEFINEVAR,
    ASSIGN,
    UNARY,
    FuncCall,
    COND,
    MODULE,
    BLOCK,
    FUNC,
    FUNC_ARG,
    RETURN,
    IF,
    WHILE,
    BREAK,
    CONTINUE,
    VAR_INC_DEC,
    FOR,
    REASSIGNVAR,
    ARRAY,
    ARRAY_ACCESS,
    ARRAY_CHANGE,
    NAMESPACE,
};



struct ASTNode {
    virtual ~ASTNode() = default;

    ast_type kind = ast_type::NONE;
    uint64_t l = 1;
    uint64_t c = 1;

    ASTNode() = default;
    ASTNode(ast_type node_kind, const token& source)
        : kind(node_kind), l(source.line), c(source.col) {}

    virtual std::string gen(generator &g);
};

using astptr = std::unique_ptr<ASTNode>;

struct Node : ASTNode {
    token t;

    explicit Node(const token& tok) : ASTNode(ast_type::JUSTNODE, tok), t(tok) {}
};

struct BinNode : ASTNode {
    token op;
    astptr left;
    astptr right;

    BinNode(const token& tok, astptr lhs, astptr rhs)
        : ASTNode(ast_type::BINARY, tok), op(tok), left(std::move(lhs)), right(std::move(rhs)) {}
};

struct UnaryNode : ASTNode {
    token op;
    astptr right;

    UnaryNode(const token& tok, astptr rhs)
        : ASTNode(ast_type::UNARY, tok), op(tok), right(std::move(rhs)) {}
};

struct VarDeclNode : ASTNode {
    
};



#endif