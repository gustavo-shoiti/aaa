#include "deep/json/array.hpp"
#include "deep/json/value.hpp"
#include "deep/json/number.hpp"

#include "gtest/gtest.h"

#include <vector>

TEST(JsonArrayTest, RetornoEsperado) {
    deep::json::array a_rei;

    a_rei.push_back(deep::json::value(deep::json::number(1)));
    a_rei.push_back(deep::json::value(deep::json::number(2)));
    a_rei.push_back(deep::json::value(deep::json::number(3)));
    a_rei.push_back(deep::json::value(deep::json::number(4)));
    a_rei.push_back(deep::json::value(deep::json::number(5)));
    a_rei.push_back(deep::json::value(deep::json::number(6)));

    size_t index = 0;
    for (auto it = a_rei.begin(); it != a_rei.end(); it++) {
        EXPECT_EQ(it->as_number().get_int(), a_rei[index].as_number().get_int());
        index++;
    }

}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
