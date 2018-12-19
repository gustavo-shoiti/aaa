#include "deep/log/detail/journal.hpp"

#include "deep/log/category.hpp"
#include "deep/log/entry.hpp"
#include "deep/log/initialization.hpp"

#include "deep/core/string_form.hpp"

#include "gtest/gtest.h"

TEST(JournalTest, GeralTest)
{
    const char * a = "TEST_LOG";
    const char * b = "EER";
    char c = 'a';
    int f = -123;
    unsigned int g = 123;
    long int h = -123;
    unsigned long int i = 123;
    long long int j = -123;
    unsigned long long int k = 123;

    deep::core::result::stack rs;
    std::vector<std::string> backend = {"journal", "syslog"};

    char ew[200]{};
    std::size_t size = 200;

    /* Default */
    int a3 = 0;
    deep::core::to_chars(ew, size, a3);

    /* Base diferente */
    a3 = 021654;
    auto s = deep::core::chars_formatter<int>();
//    s.base_ = 8;
    s.minimum_ = 12;
    s.make_chars(ew, size, a3);

    /* Default */
    deep::core::from_chars("-3333", 5, a3);

    /* Base diferente */
    auto ss = deep::core::value_formatter<int>();
    ss.base_ = 8;
    ss.make_value("021654", 6, a3);

    std::string a32;
    deep::core::to_string(a32, 123);

    /* Inicializa lista de logs a serem utilizados */
    deep::log::initialize(backend, rs);
    EXPECT_TRUE(rs.has_succedded());

    deep::log::rules r;
    r.set_level(deep::log::level::critical);

    /* Caso tenha arquivo de configuracao */
    deep::log::set_rules("sgdfe.serv", r);

    /* Seleciona a category a ser utilizada, caso nao exista utilizara a rule definida por padrao */
    deep::log::category category("sgdfe.log.suppa.test");

    /* Verifica se a category possui permissao para escrever logs de erro */
    EXPECT_TRUE(category.is_error_enabled());

    deep::log::error(category, "AI MDS QUEBROU TUDO!") << deep::log::make_argument("A", a)
                                                       << deep::log::make_argument("B", b)
                                                       << deep::log::make_argument("B", c)
                                                       << deep::log::make_argument("B", f)
                                                       << deep::log::make_argument("G", g)
                                                       << deep::log::make_argument("H", h)
                                                       << deep::log::make_argument("I", i)
                                                       << deep::log::make_argument("J", j)
                                                       << deep::log::make_argument("K", k)
                                                       << deep::log::flush();
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

