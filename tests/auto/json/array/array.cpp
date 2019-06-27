#include "deep/json/array.hpp"
#include "deep/json/value.hpp"
#include "deep/json/number.hpp"

#include "gtest/gtest.h"

#include <vector>

TEST(JsonArrayTest, RetornoEsperado) {
    deep::json::array a_rei;

    a_rei.erase(a_rei.begin() + 7);

    EXPECT_EQ(0, a_rei.size());

    a_rei.push_back(deep::json::value(deep::json::number(1)));
    a_rei.push_back(deep::json::value(deep::json::number(2)));
    a_rei.push_back(deep::json::value(deep::json::number(3)));
    a_rei.push_back(deep::json::value(deep::json::number(4)));
    a_rei.push_back(deep::json::value(deep::json::number(5)));
    a_rei.push_back(deep::json::value(deep::json::number(6)));

    EXPECT_EQ(6, a_rei.size());

    size_t index = 0;
    for (auto it = a_rei.begin(); it != a_rei.end(); it++) {
        EXPECT_EQ(it->as_number().get_int(), a_rei[index].as_number().get_int());
        index++;
    }

    a_rei.erase(a_rei.begin() + 6);

    EXPECT_EQ(6, a_rei.size());

    a_rei.erase(a_rei.begin() + 4);

    EXPECT_EQ(5, a_rei.size());

    index = 0;
    for (auto it = a_rei.begin(); it != a_rei.end(); it++) {
        switch (index) {
        case 0:
            EXPECT_EQ(1, a_rei[0].as_number().get_int());
            break;
        case 1:
            EXPECT_EQ(2, a_rei[1].as_number().get_int());
            break;
        case 2:
            EXPECT_EQ(3, a_rei[2].as_number().get_int());
            break;
        case 3:
            EXPECT_EQ(5, a_rei[3].as_number().get_int());
            break;
        case 4:
            EXPECT_EQ(6, a_rei[4].as_number().get_int());
            break;
        default:
            EXPECT_EQ(1, 2);
        }
        index++;
    }

    a_rei.erase(a_rei.begin() + 2, a_rei.begin() + 4);

    EXPECT_EQ(3, a_rei.size());

    index = 0;
    for (auto it = a_rei.begin(); it != a_rei.end(); it++) {
        switch (index) {
        case 0:
            EXPECT_EQ(1, a_rei[0].as_number().get_int());
            break;
        case 1:
            EXPECT_EQ(3, a_rei[1].as_number().get_int());
            break;
        case 2:
            EXPECT_EQ(6, a_rei[2].as_number().get_int());
            break;
        default:
            EXPECT_EQ(1, 2);
        }
        index++;
    }

}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
