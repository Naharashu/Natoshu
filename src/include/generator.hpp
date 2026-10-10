#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include "common.hpp"
#include <sstream>
#include "ast.hpp"

struct generator {
    int indent = 0;
    bool is_mod = false;
    generator *root = nullptr;
    std::string pad() {
        return std::string(static_cast<int>(indent * 4), ' ');
    }

    std::ostringstream gen_code;
    std::string header;
    std::string gencode(astptr &node) {
        return node->gen(*this);
    }

    inline void c_headers() {
        if (is_mod)
            return;
        if (header.find("<iostream>\n") == std::string::npos) {
            header += "#include <stdio.h>\n";
        }
        if (header.find("<cstdint>") == std::string::npos) {
            header += "#include <stdint.h>\n";
        }
        if (header.find("<runtime.h>") == std::string::npos) {
            header += "#include <runtime.h>\n";
            std::ostringstream check;
            header += "#define __RT_REQ_MAJ_V 0\n";
            header += "#define __RT_REQ_MIN_V 2\n";
            header += "#define __RT_REQ_PAT_V 0\n";
            check << "#if __RT_MAJOR_VER < __RT_REQ_MAJ_V\n"
                  << "    #error \"Using very out-dated version of Natoshu C Runtime!\"\n"
                  << "#elif __RT_MINOR_VER < __RT_REQ_MIN_V\n"
                  << "    #warning \"Using old version of Natoshu C Runtime!\"\n"
                  << "#elif __RT_PATCH_VER < __RT_REQ_PAT_V\n"
                  << "#endif\n";
            header += check.str();
        }
    }

    std::string generate(std::vector<astptr> &nodes) {
        c_headers();

        for (auto &x : nodes) {
            if (!x)
                continue;
            std::string c = gencode(x);
            if (c.empty())
                continue;

            if (x->kind != ast_type::MODULE && x->kind != ast_type::BLOCK && x->kind != ast_type::IF &&
                x->kind != ast_type::FUNC)
                gen_code << c + ';';

            else
                gen_code << c;
            gen_code << '\n';
        }
        return header + gen_code.str();
    }
};

#endif