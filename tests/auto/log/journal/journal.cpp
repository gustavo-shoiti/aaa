#include "deep/log/detail/journal.hpp"

#include "deep/log/category.hpp"
#include "deep/log/entry.hpp"
#include "deep/log/initialization.hpp"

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
    std::vector<std::string> backend = {"journal"};

    /* Inicializa lista de logs a serem utilizados */
    deep::log::set_backend(deep::log::backend::journald, true, rs);
    EXPECT_FALSE(rs.has_failed());

    deep::log::rules r;
    r.set_level(deep::log::level::critical);

    /* Caso tenha arquivo de configuracao */
    deep::log::set_rules("sgdfe.serv", r);

    /* Seleciona a category a ser utilizada, caso nao exista utilizara a rule definida por padrao */
    deep::log::category category("sgdfe.log.suppa.test");

    /* Verifica se a category possui permissao para escrever logs de erro */
    EXPECT_TRUE(category.is_error_enabled());

    deep::log::error(category, "AI {2} MDS QUEBROU {1} TUDO {0} {1} {2: 16| 10|}!", false, "quase", 2020) << deep::log::make_argument("A", a)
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

