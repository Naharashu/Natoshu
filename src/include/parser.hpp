#ifndef PARSER_H
#define PARSER_H

#include "common.hpp"
#include "lexer.hpp"
#include "ast.hpp"
#include "sema.hpp"
#include <cstdint>

inline SemaAnalyse sema;

struct parser {
    std::vector<token> src;
    uint64_t pos;
    std::string filename;

    token consume(TokenKind expected) {
        if(pos >= src.size()) {
            sema.error(src[pos], "Unexpected end of input\n");
            return {.kind=TokenKind::EOF_};
        }
        if(src[pos].kind != expected) {
            sema.error(src[pos], "Unexpected token " + disassemble_tok_type(src[pos].kind) + " , " + "expected " + disassemble_tok_type(expected));
        }
        return src[pos++];
    }
    token consume() {
        if(pos >= src.size()) {
            sema.error(src[pos], "Unexpected end of input\n");
            return {.kind=TokenKind::EOF_};
        }
        return src[pos++];
    }
    inline token peek() {
        if(pos >= src.size()) {
            sema.error(src[pos], "Unexpected end of input\n");
            return {.kind=TokenKind::EOF_};
        }
        return src.at(pos);
    }
    inline token peek(uint8_t i) {
        if(pos+i >= src.size()) {
            sema.error(src[pos+i], "Unexpected end of input\n");
            return {.kind=TokenKind::EOF_};
        }
        return src.at(pos+i);
    }

    std::vector<astptr> parse();
    astptr parse_statement();
    astptr parse_factor();
    astptr parse_term();
    astptr parse_unary();
    astptr parse_expr();
    astptr parse_xor();
    astptr parse_shift();
    astptr parse_and();
    astptr parse_or();
    astptr parse_and_binary();
    astptr parse_equality();
    astptr parse_comp();
    astptr parse_or_binary();
};

#endif