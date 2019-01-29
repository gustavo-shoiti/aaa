#include "deep/core/result/stack.hpp"
#include "deep/core/integral.hpp"

#include <iostream>
#include <sys/resource.h>
#include <unistd.h>

namespace {

class primeiros_erros final : public deep::core::result::category
{
public:
    using sem_ponto_e_virgula_t      = deep::core::result::code<primeiros_erros, 1>;
    using valor_truncado_t           = deep::core::result::code<primeiros_erros, 2>;
    using atribuicao_ou_comparacao_t = deep::core::result::code<primeiros_erros, 3>;

    ~primeiros_erros() override;

    const char * get_name() const noexcept override {
        return "primeiros-erros";
    }

    const char * get_message(deep::core::result::severity, int value) const noexcept override {
        if(value == primeiros_erros::sem_ponto_e_virgula_t::get_value()) {
            return "erro de ponto e virgula";
        } else if(value == primeiros_erros::valor_truncado_t::get_value()) {
            return "o valor foi truncado";
        } else if(value == primeiros_erros::atribuicao_ou_comparacao_t::get_value()) {
            return "Atribuicao ou comparacao";
        }

        this->show_invalid_value_message_and_exit(value);
    }

    void create(deep::core::result::stack::item &i, primeiros_erros::sem_ponto_e_virgula_t, const char *filename, unsigned int line) const {
        i.set_argument("filename", filename);
        i.set_argument("line", deep::core::integral_to_string(line));
    }

    void create(deep::core::result::stack::item &i, primeiros_erros::valor_truncado_t, const char * valor) const {
        i.set_argument("valor", valor);
    }

    static const primeiros_erros &instance() noexcept {
        static primeiros_erros p;
        return p;
    }
};

primeiros_erros::~primeiros_erros()
{
}

}

void setmemlimit(unsigned long u)
{
    rlimit l;

    l.rlim_cur = u;
    l.rlim_max = u;

    setrlimit(RLIMIT_AS, &l);
    getrlimit(RLIMIT_AS, &l);
}

struct _1m {
    char value[64];
};


int main()
{
    setmemlimit(128);
    deep::core::result::stack rs;

    for(int x = 0; x < 2048; ++x) {
        _1m * t = new (std::nothrow) _1m;
        if(t == nullptr) {
            std::cout << "Allocated: " << x+1 << std::endl;
            rs.push(primeiros_erros::sem_ponto_e_virgula_t(), "documento.cpp", 9);
            rs.push(primeiros_erros::valor_truncado_t(), "34");
            rs.push(primeiros_erros::sem_ponto_e_virgula_t(), "text.cpp", 58);
            break;
        }
    }

    for(const auto &item : rs) {
        std::cout << item.get_message() << std::endl;

        for(const auto &arg : item.get_argument_range()) {
            std::cout << "\t" << arg.get_name() << ": " << arg.get_value() << std::endl;
        }
    }
}
