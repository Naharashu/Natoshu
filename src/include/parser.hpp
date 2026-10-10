#ifndef PARSER_H
#define PARSER_H

#include "common.hpp"
#include "lexer.hpp"

struct parser {
    std::vector<token> src;
    uint64_t pos;
    std::string filename;

    
};

#endif