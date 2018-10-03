#include "deep/json/object.hpp"
#include "deep/json/value.hpp"

#include "gtest/gtest.h"

#include <vector>

TEST(JsonObjectTest, RetornoEsperado) {
    deep::json::object obj;

    obj.add(deep::json::member("a", deep::json::value(deep::json::number(53))));
    obj.add(deep::json::member("b", deep::json::value(deep::json::number(43))));
    obj.add(deep::json::member("c", deep::json::value(deep::json::number(54))));
    obj.add(deep::json::member("d", deep::json::value(deep::json::number(55))));

    size_t i = 0;
    std::vector<std::string> ae = {"a", "b", "c", "d"};
    for (auto it : obj) {
        EXPECT_EQ(ae[i], it.get_name());
        i++;
    }

//    if (obj["e"] == obj.end()) {
//        EXPECT_FALSE(true);
//    }
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
