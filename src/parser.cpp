#include "include/parser.hpp"



std::vector<astptr> parser::parse() {
    std::vector<std::unique_ptr<ASTNode>> parsed;
    while (peek().kind != TokenKind::EOF_)
    {
        parsed.push_back(parse_statement());
    }
    return parsed;
}