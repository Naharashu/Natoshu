#include "include/sema.hpp"
#include "include/lexer.hpp"


void SemaAnalyse::error(const token& t, const std::string& err) {
    std::cout << filename
    << ":" << t.line << ":" << t.col
    << ": error: " << err << '\n';
}

void SemaAnalyse::warn(const token& t, const std::string& warn) {
    std::cout << filename
    << ":" << t.line << ":" << t.col
    << ": warning: " << warn << '\n';
}

void SemaAnalyse::note(const token& t, const std::string& note) {
    std::cout << filename
    << ":" << t.line << ":" << t.col
    << ": note: " << note << '\n';
}