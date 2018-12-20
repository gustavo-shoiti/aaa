#include "deep/core/result/status.hpp"
#include "deep/core/show_message_and_exit.hpp"
#include "deep/core/integral.hpp"

#include "gtest/gtest.h"

class primeiros_erros : public deep::core::result::category
{
public:

    static constexpr deep::core::result::status_code<primeiros_erros, 1> sem_ponto_e_virgula{};
    static constexpr deep::core::result::status_code<primeiros_erros, 2> valor_truncado{};
    static constexpr deep::core::result::status_code<primeiros_erros, 3> atribuicao_ou_comparacao{};
    static constexpr deep::core::result::status_code<primeiros_erros, 4> warning_item{};


    ~primeiros_erros();

    const char * get_name() const noexcept {
        return "primeiros-erros";
    }

    const char * get_message(deep::core::result::severity, int value) const noexcept {
        switch(value) {
        case primeiros_erros::sem_ponto_e_virgula.get_value():
            return "erro de ponto e virgula";
        case primeiros_erros::valor_truncado.get_value():
            return "o valor foi truncado";
        case primeiros_erros::atribuicao_ou_comparacao.get_value():
            return "Atribuicao ou comparacao";
        case primeiros_erros::warning_item.get_value():
            return "Atribuicao ou comparacao";
        }

        this->item_not_found();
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

    static deep::core::result::status_item create_valor_truncado() {
        deep::core::result::status_item item(primeiros_erros::valor_truncado);
        item.set_argument("name", "value");
        return item;
    }

    static deep::core::result::status_item create_atribuicao_ou_comparacao() {
        deep::core::result::status_item item(primeiros_erros::atribuicao_ou_comparacao);
        item.set_argument("atribuicao-invalida", "metodo nao implementado");
        return item;
    }

    static deep::core::result::status_item create_warning() {
        deep::core::result::status_item item(primeiros_erros::warning_item);
        item.set_severity(deep::core::result::severity::warning);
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

TEST(ResultStatusTest, NovoResultStatus)
{
    deep::core::result::status rs;
    rs = primeiros_erros::create_ponto_e_virgula("arquivo.file", 5);
    rs.append(primeiros_erros::create_atribuicao_ou_comparacao());
    rs.append(primeiros_erros::create_valor_truncado());
}

TEST(ResultStatusTest, TesteDeComparacao)
{
    deep::core::result::status rs;
    rs = primeiros_erros::create_ponto_e_virgula("aquivo.file", 5);
    rs.append(primeiros_erros::create_atribuicao_ou_comparacao());
    rs.append(primeiros_erros::create_valor_truncado());

    deep::core::result::status rs2 = primeiros_erros::create_valor_truncado();

    ASSERT_EQ(rs, rs2);

    rs.append(primeiros_erros::create_atribuicao_ou_comparacao());
    ASSERT_EQ(rs, primeiros_erros::create_atribuicao_ou_comparacao());
}

TEST(ResultStatusTest, TesteRangeItems)
{
    deep::core::result::status rs;
    rs = primeiros_erros::create_valor_truncado();
    rs.append(primeiros_erros::create_atribuicao_ou_comparacao());
    rs.append(primeiros_erros::create_valor_truncado());
    ASSERT_EQ(rs.get_item_range().size(), 3);
    ASSERT_EQ(rs.get_severity(), deep::core::result::severity::error);

    rs.get_item_range().clear();
    ASSERT_EQ(rs.get_item_range().size(), 0);
    ASSERT_EQ(rs.get_severity(), deep::core::result::severity::success);

    rs = primeiros_erros::create_warning();
    ASSERT_EQ(rs.get_severity(), deep::core::result::severity::warning);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
