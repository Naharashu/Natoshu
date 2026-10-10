#ifndef AST_H
#define AST_H

#include <memory>
struct generator;

#include "common.hpp"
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

    ast_type kind;
    uint64_t l = 1;
    uint64_t c = 1;

    virtual std::string gen(generator &g);
};

using astptr = std::unique_ptr<ASTNode>;

struct Node : ASTNode {
    ast_type kind = ast_type::JUSTNODE;
    token t;

    Node(const token& tok) {
        t = tok;
    }
};

struct BinNode : ASTNode {
    ast_type kind = ast_type::BINARY;
    token op;
    astptr left;
    astptr right;

    BinNode(const token& t, astptr lhs, astptr rhs) {
        op = t;
        left = std::move(lhs);
        right = std::move(rhs);
    }
};

struct UnaryNode : ASTNode {
    ast_type kind = ast_type::UNARY;

    token op;
    astptr right;

    UnaryNode(const token& t, astptr rhs) {
        op = t;
        right = std::move(rhs);
    }
};

#endif