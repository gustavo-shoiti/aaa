#include "deep/json/document.hpp"

#include "gtest/gtest.h"

TEST(JsonTest, DocumentLoadWorksForNonObjectValues)
{
    deep::core::result::stack rs;
    auto doc = deep::json::document::load("\"Hello world!\"", rs);

    EXPECT_FALSE(rs.has_failed());

    if(!rs.has_failed()) {
        EXPECT_EQ(deep::json::value_type::string, doc.get_value().get_type());
        EXPECT_STREQ("Hello world!", doc.get_value().to_string().get_data());
    }

    rs.reset();

    doc = deep::json::document::load("42", rs);

    EXPECT_FALSE(rs.has_failed());

    if(!rs.has_failed()) {
        EXPECT_EQ(deep::json::value_type::number, doc.get_value().get_type());
        EXPECT_EQ(42, doc.get_value().to_number().get_integer());
    }

    rs.reset();

    doc = deep::json::document::load("null", rs);

    EXPECT_FALSE(rs.has_failed());

    if(!rs.has_failed()) {
        EXPECT_EQ(deep::json::value_type::null, doc.get_value().get_type());
    }
}
