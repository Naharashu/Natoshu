#include "include/ast.hpp"
#include "include/generator.hpp"
#include "include/lexer.hpp"

inline std::string type_in_c(const token &a) {
    std::string type;
    if (a.kind == TokenKind::CHAR)
        type = "int8_t ";
    if (a.kind == TokenKind::SHORT)
        type = "int16_t ";
    if (a.kind == TokenKind::INT)
        type = "int32_t ";
    if (a.kind == TokenKind::LONG)
        type = "int64_t ";
    if (a.kind == TokenKind::FLOAT)
        type = "float ";
    if (a.kind == TokenKind::DOUBLE)
        type = "double ";
    if (a.kind == TokenKind::STRING_T) {
        type = "string ";
    }
    if (a.kind == TokenKind::BOOL)
        type = "bool ";
    if (a.kind == TokenKind::UCHAR)
        type = "uint8_t ";
    if (a.kind == TokenKind::USHORT)
        type = "uint16_t ";
    if (a.kind == TokenKind::UINT)
        type = "uint32_t ";
    if (a.kind == TokenKind::ULONG)
        type = "uint64_t ";
    if (a.kind == TokenKind::VOID_TYPE)
        type = "void ";
    if (a.kind == TokenKind::AUTO_TYPE)
        type = "exit(1)";
    if (a.kind == TokenKind::VEC)
        type = "exit(1)";
    if (a.kind == TokenKind::STRUCT)
        type = "struct ";
    return type;
}

inline std::string op2string(TokenKind a) {
    std::string op;
    if (a == TokenKind::PLUS)
        op = " + ";
    if (a == TokenKind::MINUS)
        op = " - ";
    if (a == TokenKind::STAR)
        op = " * ";
    if (a == TokenKind::SLASH)
        op = " / ";
    if (a == TokenKind::MOD)
        op = " % ";
    if (a == TokenKind::AND)
        op = " && ";
    if (a == TokenKind::OR)
        op = " || ";
    if (a == TokenKind::XOR)
        op = " ^ ";
    if (a == TokenKind::OR_B)
        op = " | ";
    if (a == TokenKind::AND_B)
        op = " & ";
    if (a == TokenKind::NOT_B)
        op = " ~";
    if (a == TokenKind::NOT)
        op = " !";
    if (a == TokenKind::SHIFT_L)
        op = " << ";
    if (a == TokenKind::SHIFT_R)
        op = " >> ";
    return op;
}


std::string ASTNode::gen(generator &g) {
    (void)g;
    return {};
}
