#ifndef LEXER_H
#define LEXER_H

#include "common.hpp"
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

enum class TokenKind : uint8_t {
    NONE,

    PLUS,
    MINUS,
    STAR,
    SLASH,
    MOD,
    EQ,
    EQUAL,
    NOT,
    NEQUAL,
    LESS,
    LEQUAL,
    BIGGER,
    BEQUAL,
    SHIFT_L,
    SHIFT_R,
    AND,
    OR,
    AND_B,
    OR_B,
    XOR,

    L_BRACKET,
    R_BRACKET,
    L_SQ_BRACKET,
    R_SQ_BRACKET,
    L_BRACES,
    R_BRACES,
    SEMI,
    COMA,
    DOT,
    TWODOTS,
    ARROW,

    IF,
    ELSE,
    ELIF,
    WHILE,
    BREAK,
    CONTINUE,
    FOR,
    FN,
    TRUE,
    FALSE,
    CHAR,
    SHORT,
    INT,
    LONG,
    FLOAT,
    DOUBLE,
    STRING,
    BOOL,
    UCHAR,
    USHORT,
    UINT,
    ULONG,
    NULL_,
    VOID_TYPE,
    CONST,
    COMPTIME,
    AUTO_TYPE,
    RETURN,
    VEC,
    ARRAY,
    STRUCT,
    THIS,
    REF,
    MUT,
    IMPORT,
    ID,

    NUMBER,
    EOF_
};

struct token {
    TokenKind kind = TokenKind::NONE;
    uint64_t line = 1;
    uint64_t col = 1;
    std::string text;
    long long integer = 0;
    double floating = 0.0;
    bool boolean = false;
};

inline token make_token(TokenKind kind,
                        uint64_t line,
                        uint64_t col,
                        std::string text = {},
                        long long integer = 0,
                        double floating = 0.0,
                        bool boolean = false) {
    return token{kind, line, col, std::move(text), integer, floating, boolean};
}

struct lexer {
    std::vector<uint8_t> source;

    explicit lexer(const std::vector<uint8_t>& src) : source(src) {}

    std::vector<token> lex();
};

#endif