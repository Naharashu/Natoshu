#include "include/lexer.hpp"


bool is_digit(uint8_t c) {
    return c >= '0' && c <= '9';
}

bool is_letter(uint8_t c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool is_identifier_char(uint8_t c) {
    return is_letter(c) || is_digit(c) || c == '_';
}

bool match_keyword(const std::string &id, TokenKind &kind) {
    static const struct {
        const char *name;
        TokenKind kind;
    } keywords[] = {
        {"if", TokenKind::IF},          {"else", TokenKind::ELSE},
        {"elif", TokenKind::ELIF},      {"while", TokenKind::WHILE},
        {"break", TokenKind::BREAK},    {"continue", TokenKind::CONTINUE},
        {"for", TokenKind::FOR},        {"fn", TokenKind::FN},
        {"true", TokenKind::TRUE},      {"false", TokenKind::FALSE},
        {"string", TokenKind::STRING},  {"bool", TokenKind::BOOL},
        {"null", TokenKind::NULL_},     {"void", TokenKind::VOID_TYPE},
        {"const", TokenKind::CONST},    {"comptime", TokenKind::COMPTIME},
        {"auto", TokenKind::AUTO_TYPE}, {"return", TokenKind::RETURN},
        {"vec", TokenKind::VEC},        {"array", TokenKind::ARRAY},
        {"struct", TokenKind::STRUCT},  {"this", TokenKind::THIS},
        {"mut", TokenKind::MUT},        {"import", TokenKind::IMPORT},
        {"char", TokenKind::CHAR},      {"short", TokenKind::SHORT},
        {"int", TokenKind::INT},        {"long", TokenKind::LONG},
        {"float", TokenKind::FLOAT},    {"double", TokenKind::DOUBLE},
        {"uchar", TokenKind::UCHAR},    {"ushort", TokenKind::USHORT},
        {"uint", TokenKind::UINT},      {"ulong", TokenKind::ULONG},
    };

    for (const auto &entry : keywords) {
        if (id == entry.name) {
            kind = entry.kind;
            return true;
        }
    }

    kind = TokenKind::ID;
    return false;
}

void consume_multiline_comment(std::vector<uint8_t> &source, size_t &i, uint64_t &line, uint64_t &col) {
    i += 2;
    col += 2;
    while (i + 1 < source.size()) {
        if (source[i] == '*' && source[i + 1] == '/') {
            i += 2;
            col += 2;
            return;
        }
        if (source[i] == '\n') {
            ++line;
            col = 1;
        } else {
            ++col;
        }
        ++i;
    }
    throw std::runtime_error("unterminated block comment");
}


std::vector<token> lexer::lex() {
    std::vector<token> lexed;
    size_t i = 0;
    uint64_t line = 1;
    uint64_t col = 1;

    while (i < source.size()) {
        const uint8_t c = source[i];
        const uint8_t next = (i + 1 < source.size()) ? source[i + 1] : '\0';
        const uint64_t start_line = line;
        const uint64_t start_col = col;

        if (c == ' ' || c == '\t' || c == '\r') {
            ++i;
            ++col;
            continue;
        }

        if (c == '\n') {
            ++line;
            col = 1;
            ++i;
            continue;
        }

        switch (c) {
            case '+':
                lexed.push_back(make_token(TokenKind::PLUS, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '-':
                if (next == '>') {
                    lexed.push_back(make_token(TokenKind::ARROW, start_line, start_col));
                    ++i;
                    ++col;
                    continue;
                }
                lexed.push_back(make_token(TokenKind::MINUS, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '*':
                lexed.push_back(make_token(TokenKind::STAR, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '%':
                lexed.push_back(make_token(TokenKind::MOD, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '(':
                lexed.push_back(make_token(TokenKind::L_BRACKET, start_line, start_col));
                ++i;
                ++col;
                continue;
            case ')':
                lexed.push_back(make_token(TokenKind::R_BRACKET, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '[':
                lexed.push_back(make_token(TokenKind::L_SQ_BRACKET, start_line, start_col));
                ++i;
                ++col;
                continue;
            case ']':
                lexed.push_back(make_token(TokenKind::R_SQ_BRACKET, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '{':
                lexed.push_back(make_token(TokenKind::L_BRACES, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '}':
                lexed.push_back(make_token(TokenKind::R_BRACES, start_line, start_col));
                ++i;
                ++col;
                continue;
            case ';':
                lexed.push_back(make_token(TokenKind::SEMI, start_line, start_col));
                ++i;
                ++col;
                continue;
            case ',':
                lexed.push_back(make_token(TokenKind::COMA, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '.':
                lexed.push_back(make_token(TokenKind::DOT, start_line, start_col));
                ++i;
                ++col;
                continue;
            case ':':
                lexed.push_back(make_token(TokenKind::TWODOTS, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '=':
                if (next == '=') {
                    lexed.push_back(make_token(TokenKind::EQUAL, start_line, start_col));
                    i += 2;
                    col += 2;
                    continue;
                }
                lexed.push_back(make_token(TokenKind::EQ, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '>':
                if (next == '=') {
                    lexed.push_back(make_token(TokenKind::BEQUAL, start_line, start_col));
                    i += 2;
                    col += 2;
                    continue;
                }
                if (next == '>') {
                    lexed.push_back(make_token(TokenKind::SHIFT_R, start_line, start_col));
                    i += 2;
                    col += 2;
                    continue;
                }
                lexed.push_back(make_token(TokenKind::BIGGER, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '<':
                if (next == '=') {
                    lexed.push_back(make_token(TokenKind::LEQUAL, start_line, start_col));
                    i += 2;
                    col += 2;
                    continue;
                }
                if (next == '<') {
                    lexed.push_back(make_token(TokenKind::SHIFT_L, start_line, start_col));
                    i += 2;
                    col += 2;
                    continue;
                }
                lexed.push_back(make_token(TokenKind::LESS, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '!':
                if (next == '=') {
                    lexed.push_back(make_token(TokenKind::NEQUAL, start_line, start_col));
                    i += 2;
                    col += 2;
                    continue;
                }
                lexed.push_back(make_token(TokenKind::NOT, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '~':
                lexed.push_back(make_token(TokenKind::NOT_B, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '&':
                if (next == '&') {
                    lexed.push_back(make_token(TokenKind::AND, start_line, start_col));
                    i += 2;
                    col += 2;
                    continue;
                }
                lexed.push_back(make_token(TokenKind::AND_B, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '|':
                if (next == '|') {
                    lexed.push_back(make_token(TokenKind::OR, start_line, start_col));
                    i += 2;
                    col += 2;
                    continue;
                }
                lexed.push_back(make_token(TokenKind::OR_B, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '^':
                lexed.push_back(make_token(TokenKind::XOR, start_line, start_col));
                ++i;
                ++col;
                continue;
            case '/':
                if (next == '/') {
                    while (i < source.size() && source[i] != '\n') {
                        ++i;
                    }
                    continue;
                }
                if (next == '*') {
                    consume_multiline_comment(source, i, line, col);
                    continue;
                }
                lexed.push_back(make_token(TokenKind::SLASH, start_line, start_col));
                ++i;
                ++col;
                continue;
            default:
                break;
        }

        if (is_letter(c) || c == '_') {
            std::string identifier;
            while (i < source.size() && is_identifier_char(source[i])) {
                identifier.push_back(static_cast<char>(source[i]));
                ++i;
                ++col;
            }

            TokenKind kind = TokenKind::NONE;
            if (match_keyword(identifier, kind)) {
                if (kind == TokenKind::TRUE) {
                    lexed.push_back(make_token(kind, start_line, start_col, identifier, 0, 0.0, true));
                } else if (kind == TokenKind::FALSE) {
                    lexed.push_back(make_token(kind, start_line, start_col, identifier, 0, 0.0, false));
                } else if (kind == TokenKind::NULL_) {
                    lexed.push_back(make_token(kind, start_line, start_col, identifier));
                } else {
                    lexed.push_back(make_token(kind, start_line, start_col, identifier));
                }
            } else {
                lexed.push_back(make_token(TokenKind::ID, start_line, start_col, identifier));
            }
            continue;
        }

        if (c == '"') {
            std::string literal;
            ++i;
            ++col;
            while (i < source.size() && source[i] != '"') {
                if (source[i] == '\\' && i + 1 < source.size()) {
                    ++i;
                    switch (source[i]) {
                        case 'n':
                            literal.push_back('\n');
                            break;
                        case 't':
                            literal.push_back('\t');
                            break;
                        case 'r':
                            literal.push_back('\r');
                            break;
                        case '"':
                            literal.push_back('"');
                            break;
                        case '\\':
                            literal.push_back('\\');
                            break;
                        default:
                            literal.push_back(static_cast<char>(source[i]));
                            break;
                    }
                } else {
                    literal.push_back(static_cast<char>(source[i]));
                }
                ++i;
                ++col;
            }
            if (i >= source.size()) {
                throw std::runtime_error("unterminated string literal");
            }
            ++i;
            ++col;
            lexed.push_back(make_token(TokenKind::STRING, start_line, start_col, literal));
            continue;
        }

        if (c == '\'') {
            if (i + 2 >= source.size()) {
                throw std::runtime_error("unterminated character literal");
            }
            const char value = static_cast<char>(source[i + 1]);
            i += 3;
            col += 3;
            lexed.push_back(make_token(TokenKind::CHAR,
                                       start_line,
                                       start_col,
                                       std::string(1, value),
                                       static_cast<long long>(value)));
            continue;
        }

        if (is_digit(c)) {
            std::string number;
            while (i < source.size() && (is_digit(source[i]) || source[i] == '.')) {
                number.push_back(static_cast<char>(source[i]));
                ++i;
                ++col;
            }

            if (number.find('.') != std::string::npos) {
                const double value = std::stod(number);
                lexed.push_back(make_token(TokenKind::NUMBER, start_line, start_col, number, 0, value));
            } else {
                const uint64_t value = std::strtoull(number.c_str(), nullptr, 10);
                lexed.push_back(
                    make_token(TokenKind::NUMBER, start_line, start_col, number, static_cast<long long>(value)));
            }
            continue;
        }

        throw std::runtime_error(std::string("unexpected character: '") + static_cast<char>(c) + "' at " +
                                 std::to_string(start_line) + ":" + std::to_string(start_col));
    }

    lexed.push_back(make_token(TokenKind::EOF_, line, col));
    return lexed;
}
