#include "deep/core/result/status.hpp"
#include "deep/core/integral.hpp"

#include <iostream>
#include <sys/resource.h>
#include <unistd.h>

namespace {

class primeiros_erros : public deep::core::result::category
{
public:

    static constexpr deep::core::result::status_code<primeiros_erros, 1> sem_ponto_e_virgula{};
    static constexpr deep::core::result::status_code<primeiros_erros, 2> valor_truncado{};
    static constexpr deep::core::result::status_code<primeiros_erros, 3> atribuicao_ou_comparacao{};

    ~primeiros_erros();

    const char * get_name() const noexcept {
        return "primeiros-erros";
    }

    const char * get_message(deep::core::result::severity, int value) const noexcept {
        if(value == primeiros_erros::sem_ponto_e_virgula.get_value()) {
            return "erro de ponto e virgula";
        } else if(value == primeiros_erros::valor_truncado.get_value()) {
            return "o valor foi truncado";
        } else if(value == primeiros_erros::atribuicao_ou_comparacao.get_value()) {
            return "Atribuicao ou comparacao";
        }

        deep::core::show_message_and_exit("Valor nao identificado para os primeiros_erros", 1);
    }

    id_value get_id() const noexcept {
        static char p;
        return reinterpret_cast<id_value>(&p);
    }

    static deep::core::result::status_item create_ponto_e_virgula(const char *filename, unsigned int line) {
        deep::core::result::status_item item(primeiros_erros::sem_ponto_e_virgula);
        item.set_argument("filename", filename);
        item.set_argument("line", deep::core::integral_to_string(line));
        return item;
    }

    static deep::core::result::status_item create_valor_truncado(const char * valor) {
        deep::core::result::status_item item(primeiros_erros::valor_truncado);
        item.set_argument("valor", valor);
        return item;
    }

private:
    friend deep::core::result::status_item;
    static primeiros_erros& instance() {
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
    deep::core::result::status rs;

    for(int x = 0; x < 2048; ++x) {
        _1m * t = new (std::nothrow) _1m;
        if(t == nullptr) {
            std::cout << "Allocated: " << x+1 << std::endl;
            rs.append(primeiros_erros::create_ponto_e_virgula("documento.cpp", 9));
            rs.append(primeiros_erros::create_valor_truncado("34"));
            rs.append(primeiros_erros::create_ponto_e_virgula("text.cpp", 58));
            break;
        }
    }

    for(decltype(auto) item : rs.get_item_range()) {
        std::cout << item.get_message() << std::endl;

        for(decltype(auto) arg : item.get_argument_range()) {
            std::cout << "\t" << arg.get_name() << ": " << arg.get_value() << std::endl;
        }
    }
}
