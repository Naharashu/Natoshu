#ifndef TABLE_HPP
#define TABLE_HPP

#include "common.hpp"
#include "lexer.hpp"
#include <unordered_map>

struct Symbol {
    std::string name;
    bool is_const;
    bool is_func;
    bool is_ptr;
    bool is_array;
    size_t size;
    TokenKind kind;
};

extern std::vector<std::unordered_map<std::string, std::unordered_map<std::string, Symbol>>> table;

#endif