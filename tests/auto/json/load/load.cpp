#include "deep/json/document.hpp"
#include "deep/json/object.hpp"
#include "deep/json/number.hpp"
#include "deep/json/string.hpp"
#include "deep/json/array.hpp"
#include "deep/json/boolean.hpp"

#include "gtest/gtest.h"

TEST(JsonLoadTest, CanParseAnExampleDocumentFromIETF)
{
    /* https://tools.ietf.org/html/rfc8259#section-13 */

    const char json_text[] = R"EOF({
                                     "Image": {
                                         "Width":  800,
                                         "Height": 600,
                                         "Title":  "View from 15th Floor",
                                         "Thumbnail": {
                                             "Url":    "http://www.example.com/image/481989943",
                                             "Height": 125,
                                             "Width":  100
                                         },
                                         "Animated" : false,
                                         "IDs": [116, 943, 234, 38793]
                                       }
                                   }
                             )EOF";

    deep::core::result::stack rs;
    deep::json::document doc = deep::json::document::load(json_text, rs);

    ASSERT_FALSE(rs.has_failed());

    deep::json::value document_value = doc.get_value();

    ASSERT_TRUE(document_value.is_object());

    deep::json::object document_object = document_value.to_object();

    EXPECT_EQ(document_object.size(), 1);
    ASSERT_TRUE(document_object.contains("Image"));

    deep::json::value &image_value = document_object.at("Image");

    ASSERT_TRUE(image_value.is_object());

    deep::json::object image_object = image_value.to_object();

    EXPECT_EQ(image_object.size(), 6);

    EXPECT_TRUE(image_object.contains("Width"));
    EXPECT_TRUE(image_object["Width"].is_number());
    EXPECT_EQ(image_object["Width"].to_number().get_int(), 800);

    EXPECT_TRUE(image_object.contains("Height"));
    EXPECT_TRUE(image_object["Height"].is_number());
    EXPECT_EQ(image_object["Height"].to_number().get_int(), 600);

    EXPECT_TRUE(image_object.contains("Title"));
    EXPECT_TRUE(image_object["Title"].is_string());
    EXPECT_EQ(image_object["Title"].to_string(), "View from 15th Floor");

    EXPECT_TRUE(image_object.contains("Animated"));
    EXPECT_TRUE(image_object["Animated"].is_boolean());
    EXPECT_EQ(image_object["Animated"].to_boolean(), false);

    EXPECT_TRUE(image_object.contains("IDs"));
    EXPECT_TRUE(image_object["IDs"].is_array());

    deep::json::array ids_array = image_object["IDs"].to_array();

    ASSERT_EQ(ids_array.size(), 4);
    EXPECT_TRUE(ids_array[0].is_number());
    EXPECT_EQ(ids_array[0].to_number().get_int(), 116);
    EXPECT_TRUE(ids_array[1].is_number());
    EXPECT_EQ(ids_array[1].to_number().get_int(), 943);
    EXPECT_TRUE(ids_array[2].is_number());
    EXPECT_EQ(ids_array[2].to_number().get_int(), 234);
    EXPECT_TRUE(ids_array[3].is_number());
    EXPECT_EQ(ids_array[3].to_number().get_int(), 38793);

    ASSERT_TRUE(image_object.contains("Thumbnail"));

    deep::json::value &thumbnail_value = image_object.at("Thumbnail");

    ASSERT_TRUE(thumbnail_value.is_object());

    deep::json::object thumbnail_object = thumbnail_value.to_object();

    EXPECT_EQ(thumbnail_object.size(), 3);

    EXPECT_TRUE(thumbnail_object.contains("Url"));
    EXPECT_TRUE(thumbnail_object["Url"].is_string());
    EXPECT_EQ(thumbnail_object["Url"].to_string(), "http://www.example.com/image/481989943");

    EXPECT_TRUE(thumbnail_object.contains("Height"));
    EXPECT_TRUE(thumbnail_object["Height"].is_number());
    EXPECT_EQ(thumbnail_object["Height"].to_number().get_int(), 125);

    EXPECT_TRUE(thumbnail_object.contains("Width"));
    EXPECT_TRUE(thumbnail_object["Width"].is_number());
    EXPECT_EQ(thumbnail_object["Width"].to_number().get_int(), 100);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
