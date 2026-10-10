#ifndef AST_H
#define AST_H

#include <memory>
struct generator;

#include "common.hpp"
#include <cstdint>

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

#endif