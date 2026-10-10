#ifndef SEMA_H
#define SEMA_H

#include "common.hpp"
#include "lexer.hpp"

inline bool is_int_type(const token& t) {
    if(t.kind<=TokenKind::ULONG&&t.kind>=TokenKind::UCHAR) return true;
    if(t.kind<=TokenKind::LONG&&t.kind>=TokenKind::CHAR) return true;
    return false;
}

inline bool is_type(const token& t) {
    if(is_int_type(t)) return true;
    if(t.kind == TokenKind::BOOL || t.kind == TokenKind::VEC || t.kind == TokenKind::ARRAY || t.kind == TokenKind::STRUCT) return true;
    return false;
}

inline bool illegal_varname(const token& t) {
    if(t.text=="") return true;
    else return false;
}


struct SemaAnalyse {
    std::string filename;
    void error(const token& t, const std::string& err);
    void warn(const token& t, const std::string& warn);
    void note(const token& t, const std::string& note);

    // type name;
    inline bool is_good_var_decl_noval(std::vector<token>& lexed, size_t start) {
        if(!is_type(lexed[start])) {
            error(lexed[start], "expected type");
            return true;
        }
        else if(illegal_varname(lexed[start+1])) {
            error(lexed[start+1], "cannot declare variable with that name");
            return true;
        }
        else if(lexed[start+2].kind!=TokenKind::SEMI) {
            error(lexed[start+1], "expected ';'");
            return true;
        }
        return false;
    }
};


#endif