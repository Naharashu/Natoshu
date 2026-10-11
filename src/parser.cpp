#include "include/parser.hpp"
#include "include/ast.hpp"
#include "include/lexer.hpp"
#include <memory>

astptr parser::parse_factor() {
    token t = peek();

    if(t.kind == TokenKind::NUMBER) {
        consume(t.kind);
        return std::make_unique<Node>(t);
    }
    if (t.kind == TokenKind::L_BRACKET) {   
        consume();
        astptr node = parse_or();         
        consume(TokenKind::R_BRACKET);
        return node;
    }
    sema.error(t, "Unexpected token");
    return nullptr;
}

astptr parser::parse_unary() {
    token op = peek();
    if (op.kind == TokenKind::PLUS || op.kind == TokenKind::MINUS || op.kind == TokenKind::NOT || op.kind == TokenKind::NOT_B)
    {
        consume();
        astptr unary = parse_unary();
        return std::make_unique<UnaryNode>(op, std::move(unary));
    }
    return parse_factor();
}

astptr parser::parse_term() {
    astptr node = parse_unary();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::STAR && op.kind != TokenKind::SLASH && op.kind != TokenKind::MOD)
            break;

        consume();
        astptr rhs = parse_unary();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}

astptr parser::parse_expr() {
    astptr node = parse_term();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::PLUS && op.kind != TokenKind::MINUS)
            break;

        consume();
        astptr rhs = parse_term();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}

astptr parser::parse_shift() {
    astptr node = parse_expr();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::SHIFT_L && op.kind != TokenKind::SHIFT_R)
            break;

        consume();
        astptr rhs = parse_expr();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}

astptr parser::parse_and_binary() {
    astptr node = parse_shift();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::AND_B)
            break;

        consume();
        astptr rhs = parse_shift();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}

astptr parser::parse_xor() {
    astptr node = parse_and_binary();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::XOR)
            break;

        consume();
        astptr rhs = parse_and_binary();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}

astptr parser::parse_or_binary() {
    astptr node = parse_xor();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::OR_B)
            break;

        consume();
        astptr rhs = parse_xor();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}

astptr parser::parse_comp() {
    astptr node = parse_or_binary();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::LESS && op.kind != TokenKind::BIGGER && op.kind != TokenKind::BEQUAL && op.kind != TokenKind::LEQUAL)
            break;

        consume();
        astptr rhs = parse_or_binary();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}

astptr parser::parse_equality() {
    astptr node = parse_comp();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::EQUAL && op.kind != TokenKind::NEQUAL)
            break;

        consume();
        astptr rhs = parse_comp();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}

astptr parser::parse_and() {
    astptr node = parse_equality();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::AND)
            break;

        consume();
        astptr rhs = parse_equality();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}

astptr parser::parse_or() {
    astptr node = parse_and();

    while (true)
    {
        token op = peek();
        if (op.kind != TokenKind::OR)
            break;

        consume();
        astptr rhs = parse_and();
        node = std::make_unique<BinNode>(op, std::move(node), std::move(rhs));
    }

    return node;
}


astptr parser::parse_statement() {
    token tok = peek();

    switch(tok.kind) {
        default:
            return parse_or();
    }
}


std::vector<astptr> parser::parse() {
    std::vector<std::unique_ptr<ASTNode>> parsed;
    while (peek().kind != TokenKind::EOF_)
    {
        parsed.push_back(parse_statement());
    }
    return parsed;
}