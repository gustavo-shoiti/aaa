#include "deep/core/result_status.hpp"

#include "gtest/gtest.h"

enum class test_enum_erro : int {
    primeiros_erros, /* :) */
    segundos_erros
};

class error_category final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override { return "error-category-name"; }
    std::string get_message(deep::core::result_severity, int) const override { return "erro de teste"; }
};

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct result_status_can_be_constructed<test_enum_erro>
{
    static constexpr bool value = true;
};

template <> struct result_category_for_enum<test_enum_erro>
{
    static deep::core::result_category& get(const test_enum_erro &) noexcept { static error_category e;
                                                                  return e; }
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

TEST(ResultStatusTest, CompareErrors)
{
    deep::core::result_status rs;
    rs = test_enum_erro::primeiros_erros;

    EXPECT_EQ(test_enum_erro::primeiros_erros, rs);
}

TEST(ResultStatusTest, CompareArguments)
{
    deep::core::result_status rs(test_enum_erro::segundos_erros);
    std::string value = "destructor-error";
    rs.set_argument("description", value);

    EXPECT_EQ(rs.get_argument_value("description"), value);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
