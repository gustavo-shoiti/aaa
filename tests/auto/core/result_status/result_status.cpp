#include "deep/core/result/stack.hpp"

#include "gtest/gtest.h"

namespace {

class test_category;

namespace test_code {

static deep::core::result::code<test_category, 1> invalid_argument;
static deep::core::result::code<test_category, 2> another_error_code;

}

class test_category final : public deep::core::result::category
{
public:
    const char *get_name() const noexcept override {
        return "auto-test-category";
    }

    const char *get_message(int value) const noexcept override {
        switch(value) {
        case test_code::invalid_argument.get_value():
            return "Invalid argument";

        case test_code::another_error_code.get_value():
            return "Another error";
        }

        return nullptr;
    }

    void create(deep::core::result::stack::item &/*i*/, decltype(test_code::invalid_argument) /*code*/) const {

    }

    void create(deep::core::result::stack::item &i, decltype(test_code::another_error_code) /*code*/, const std::string &arg1, const std::string &arg2) const {
        i.set_argument("argument_01", arg1);
        i.set_argument("other_arg", arg2);
    }

    static test_category &instance() {
        static test_category cat;
        return cat;
    }
};

}

TEST(ResultStatusTest, DefaultConstructedIsSuccess)
{
    deep::core::result::stack rs;

    EXPECT_FALSE(rs.has_failed());
    EXPECT_EQ(rs.begin(), rs.end());
}

TEST(ResultStatusTest, CanBeConstructedFromCode)
{
    deep::core::result::stack rs = test_code::invalid_argument;

    EXPECT_EQ(test_code::invalid_argument.get_value(), rs.get_value());
    EXPECT_EQ(test_code::invalid_argument.get_category(), rs.get_category());
    EXPECT_EQ(test_code::invalid_argument, rs);
    EXPECT_TRUE(rs.has_failed());
    ASSERT_NE(rs.begin(), rs.end());
    EXPECT_EQ(++rs.begin(), rs.end());
}

TEST(ResultStatusTest, MoveOperationResetsTheMovedFromObject)
{
    {
        deep::core::result::stack rs1 = test_code::invalid_argument;

        ASSERT_EQ(test_code::invalid_argument.get_value(), rs1.get_value());
        ASSERT_EQ(test_code::invalid_argument.get_category(), rs1.get_category());
        ASSERT_EQ(test_code::invalid_argument, rs1);

        deep::core::result::stack rs2 = std::move(rs1);

        EXPECT_EQ(test_code::invalid_argument.get_value(), rs2.get_value());
        EXPECT_EQ(test_code::invalid_argument.get_category(), rs2.get_category());
        EXPECT_EQ(test_code::invalid_argument, rs2);

        EXPECT_FALSE(rs1.has_failed());
        EXPECT_EQ(rs1.begin(), rs1.end());
    }

    {
        deep::core::result::stack rs1 = test_code::invalid_argument;
        deep::core::result::stack rs2;

        rs1 = std::move(rs2);

        EXPECT_FALSE(rs2.has_failed());
        EXPECT_EQ(rs2.begin(), rs2.end());

        EXPECT_FALSE(rs1.has_failed());
        EXPECT_EQ(rs1.begin(), rs1.end());
    }
}

TEST(ResultStatusTest, PushOperationPreprendsTheNewItem)
{
    deep::core::result::stack rs1 = test_code::invalid_argument;

    ASSERT_EQ(1, std::distance(rs1.begin(), rs1.end()));
    EXPECT_EQ(test_code::invalid_argument, rs1);

    auto it = rs1.begin();

    EXPECT_EQ(test_code::invalid_argument.get_value(), it->get_value());
    EXPECT_EQ(test_code::invalid_argument.get_category(), it->get_category());
    EXPECT_EQ(test_code::invalid_argument, *it);

    {
        auto &args = it->get_argument_range();

        EXPECT_EQ(0, std::distance(args.begin(), args.end()));
    }
}

TEST(ResultStatusTest, PushOperationWorksLikeAssignOnDefaultConstructedStatus)
{
    deep::core::result::stack rs1;

    EXPECT_EQ(0, std::distance(rs1.begin(), rs1.end()));

    rs1.push(test_code::invalid_argument);

    EXPECT_EQ(1, std::distance(rs1.begin(), rs1.end()));
}

TEST(ResultStatusTest, CopyOperationGenerateTheCorrectItemOrder)
{
    deep::core::result::stack rs1;

    rs1.push(test_code::another_error_code, "aaaaaaa", "00");
    rs1.push(test_code::invalid_argument);

    deep::core::result::stack copy_constructed(rs1);
    deep::core::result::stack copy_assigned;

    copy_assigned = rs1;

    for(const deep::core::result::stack *s : {&rs1, &copy_assigned, &copy_constructed}) {
        auto item_it = s->begin();

        ASSERT_EQ(2, std::distance(item_it, s->end()));

        EXPECT_EQ(test_code::invalid_argument, *item_it);

        {
            auto &args = item_it->get_argument_range();

            EXPECT_EQ(0, std::distance(args.begin(), args.end()));
        }

        item_it++;

        EXPECT_EQ(test_code::another_error_code, *item_it);

        {
            auto &args = item_it->get_argument_range();
            auto args_it = args.begin();

            ASSERT_EQ(2, std::distance(args_it, args.end()));
            EXPECT_STREQ("argument_01", args_it->get_name());
            EXPECT_STREQ("aaaaaaa", args_it->get_value());

            args_it++;

            EXPECT_STREQ("other_arg", args_it->get_name());
            EXPECT_STREQ("00", args_it->get_value());
        }
    }
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
