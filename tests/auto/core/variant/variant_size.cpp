#include "deep/core/variant.hpp"

#include "gtest/gtest.h"

namespace deep_test {

template <typename V, std::size_t S>
struct variant_size_test_helper {
    using type = V;
    static constexpr std::size_t size = S;
};

}

template <typename V, std::size_t S>
constexpr std::size_t deep_test::variant_size_test_helper<V, S>::size;

template <typename T>
class VariantSizeTest : public ::testing::Test {};

TYPED_TEST_CASE_P(VariantSizeTest);

TYPED_TEST_P(VariantSizeTest, ReturnsCorrectValuesForAllSpecializations) {
    EXPECT_EQ(TypeParam::size, deep::core::variant_size<typename TypeParam::type>::value);
    EXPECT_EQ(TypeParam::size, deep::core::variant_size<const typename TypeParam::type>::value);
    EXPECT_EQ(TypeParam::size, deep::core::variant_size<volatile typename TypeParam::type>::value);
    EXPECT_EQ(TypeParam::size, deep::core::variant_size<const volatile typename TypeParam::type>::value);

    EXPECT_TRUE((std::is_base_of<std::integral_constant<std::size_t, TypeParam::size>, deep::core::variant_size<typename TypeParam::type>>::value));
}

REGISTER_TYPED_TEST_CASE_P(VariantSizeTest, ReturnsCorrectValuesForAllSpecializations);

using TestTypes = ::testing::Types<
                      deep_test::variant_size_test_helper<deep::core::variant<void *>, 1>,
                      deep_test::variant_size_test_helper<deep::core::variant<long, long, void *, double>, 4>
                  >;

INSTANTIATE_TYPED_TEST_CASE_P(VSTPrefix, VariantSizeTest, TestTypes);
