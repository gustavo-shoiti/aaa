#include "deep/core/propagate_const.hpp"

#include "gtest/gtest.h"

/*
* TODO: need to test:
*
*    - exception specification of each member
*    - implicit/explicit conversions
*    - comparsion operators
*    - compatibility with pointer-like classes
*/

TEST(PropagateConstTest, WorksForPointerToObject)
{
    struct S {
        int *pi_;
        deep::core::propagate_const<int *> pc_;
    };

    S s1;
    const S s2{};

    EXPECT_TRUE((std::is_same<int &, decltype(*s1.pi_)>::value));
    EXPECT_TRUE((std::is_same<int &, decltype(*s1.pc_)>::value));
    EXPECT_TRUE((std::is_same<int &, decltype(*s2.pi_)>::value));
    EXPECT_TRUE((std::is_same<const int &, decltype(*s2.pc_)>::value));
}
