#include "deep/json/document.hpp"
#include "deep/json/object.hpp"
#include "deep/json/null.hpp"
#include "deep/json/array.hpp"
#include "deep/json/string.hpp"
#include "deep/json/number.hpp"
#include "deep/json/boolean.hpp"

#include "gtest/gtest.h"

#include <string>

TEST(JsonSaveTest, SavesObjectCorrectly)
{
    deep::json::object data_obj;

    data_obj["sub1"] = false;
    data_obj["sub2"] = 0xFFFFFFFF;

    deep::json::array a;

    a.push_back({});
    a.push_back(true);
    a.push_back("str");
    a.push_back(0x8FFFFFFFF);

    deep::json::object obj;

    obj["name"] = "asdasdjk";
    obj["value"] = -15;
    obj["data"] = data_obj;
    obj["a"] = a;
    obj["nothing"] = deep::json::null();

    deep::core::result::stack rs;
    deep::core::byte_array ba = deep::json::document::save(deep::json::document(obj), rs);

    ASSERT_FALSE(rs.has_failed());

    std::string saved_value(reinterpret_cast<const char *>(ba.data()), ba.size());
    std::string expected_value = "{"
                                     "\"name\":\"asdasdjk\","
                                     "\"value\":-15,"
                                     "\"data\":{"
                                         "\"sub1\":false,"
                                         "\"sub2\":4294967295"
                                     "},"
                                     "\"a\":["
                                         "null,"
                                         "true,"
                                         "\"str\","
                                         "38654705663"
                                     "],"
                                     "\"nothing\":null"
                                 "}";

    EXPECT_EQ(saved_value, expected_value);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
