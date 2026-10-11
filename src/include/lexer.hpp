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
    NOT_B,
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
    STRING_T,
    FLOATING_VAL,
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

inline std::string disassemble_tok_type(TokenKind type) {
  switch (type) {
    case TokenKind::CHAR:
      return "char";
    case TokenKind::SHORT:
      return "short";
    case TokenKind::INT:
      return "int";
    case TokenKind::LONG:
      return "long";
    case TokenKind::AUTO_TYPE:
      return "auto";
    case TokenKind::UCHAR: 
      return "uchar";
    case TokenKind::USHORT:
      return "ushort";
    case TokenKind::UINT:
      return "uint";
    case TokenKind::ULONG:
      return "ulong";
    case TokenKind::FLOAT:
      return "float";
    case TokenKind::DOUBLE:
      return "double";
    case TokenKind::BOOL:
      return "bool";
    case TokenKind::STRING_T:
      return "string";
    case TokenKind::SEMI:
      return ";";
    case TokenKind::COMA:
      return ",";
    case TokenKind::DOT:
      return ".";
    case TokenKind::ID:
      return "ID";
    case TokenKind::L_BRACKET:
      return "(";
    case TokenKind::R_BRACKET:
      return ")";
    case TokenKind::L_SQ_BRACKET:
      return "[";
    case TokenKind::R_SQ_BRACKET:
      return "]";
    case TokenKind::L_BRACES:
      return "{";
    case TokenKind::R_BRACES:
      return "}";
    case TokenKind::NUMBER:
      return "number";
    case TokenKind::FLOATING_VAL:
      return "floating point number";
    case TokenKind::FN:
      return "fn";
    case TokenKind::RETURN:
      return "return";
    case TokenKind::WHILE:
      return "while";
    case TokenKind::FOR:
      return "for";
    case TokenKind::IMPORT:
      return "import";
    case TokenKind::THIS:
      return "this";
    case TokenKind::REF:
      return "ref";
    case TokenKind::IF:
      return "if";
    case TokenKind::ELIF:
      return "elif";
    case TokenKind::ELSE:
      return "else";
    case TokenKind::TRUE:
      return "true";
    case TokenKind::FALSE:
      return "false";
    case TokenKind::PLUS:
      return "+";
    case TokenKind::MINUS:
      return "-";
    case TokenKind::STAR:
      return "*";
    case TokenKind::SLASH:
      return "/";
    case TokenKind::MOD:
      return "%";
    case TokenKind::EQ:
      return "=";
    case TokenKind::AND:
      return "and";
    case TokenKind::OR:
      return "or";
    case TokenKind::LESS:
      return "<";
    case TokenKind::BIGGER:
      return ">";
    case TokenKind::LEQUAL:
      return "<=";
    case TokenKind::BEQUAL:
      return ">=";
    case TokenKind::NEQUAL:
      return "!=";
    case TokenKind::EQUAL:
      return "==";
    case TokenKind::CONST:
      return "const";
    case TokenKind::XOR:
      return "xor";
    case TokenKind::AND_B:
      return "bitwise and";
    case TokenKind::OR_B:
      return "bitwise or";
    case TokenKind::EOF_:
      return "EOF";
    default:
      return "unknown token";
  }
}

#endif