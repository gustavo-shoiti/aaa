#include "deep/launcher/initialization.hpp"

#include "gtest/gtest.h"

namespace {

class environment : public ::testing::Environment
{
    void SetUp() override
    {
        deep::core::result::stack rs;
        deep::launcher::global_initialize(rs);
    }

    void TearDown() override
    {
        deep::launcher::global_finalize();
    }
};

}

int main(int argc, char **argv)
{
    ::testing::AddGlobalTestEnvironment(new environment);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
