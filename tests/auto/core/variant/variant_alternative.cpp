#include "deep/core/variant.hpp"

#include "gtest/gtest.h"

namespace deep_test {

template <typename V, std::size_t I, typename T>
struct variant_alternative_test_helper {
    using variant_type = V;
    using expected_type = T;
    static constexpr std::size_t index = I;
};

}

template <typename T>
class VariantAlternativeTest : public ::testing::Test {};

TYPED_TEST_SUITE_P(VariantAlternativeTest);

TYPED_TEST_P(VariantAlternativeTest, DetectsTheCorrectAlternative) {
    using variant_type = typename TypeParam::variant_type;
    using expected_type = typename TypeParam::expected_type;

    EXPECT_TRUE((std::is_same<typename deep::core::variant_alternative<TypeParam::index, variant_type>::type, expected_type>::value));
    EXPECT_TRUE((std::is_same<typename deep::core::variant_alternative<TypeParam::index, const variant_type>::type, const expected_type>::value));
    EXPECT_TRUE((std::is_same<typename deep::core::variant_alternative<TypeParam::index, volatile variant_type>::type, volatile expected_type>::value));
    EXPECT_TRUE((std::is_same<typename deep::core::variant_alternative<TypeParam::index, const volatile variant_type>::type, const volatile expected_type>::value));

    EXPECT_TRUE((std::is_same<deep::core::variant_alternative_t<TypeParam::index, variant_type>, expected_type>::value));
    EXPECT_TRUE((std::is_same<deep::core::variant_alternative_t<TypeParam::index, const variant_type>, const expected_type>::value));
    EXPECT_TRUE((std::is_same<deep::core::variant_alternative_t<TypeParam::index, volatile variant_type>, volatile expected_type>::value));
    EXPECT_TRUE((std::is_same<deep::core::variant_alternative_t<TypeParam::index, const volatile variant_type>, const volatile expected_type>::value));
}

REGISTER_TYPED_TEST_SUITE_P(VariantAlternativeTest, DetectsTheCorrectAlternative);

using TestTypes = ::testing::Types<
                      deep_test::variant_alternative_test_helper<deep::core::variant<int, void *, const void *, double>, 0, int>,
                      deep_test::variant_alternative_test_helper<deep::core::variant<int, void *, const void *, double>, 1, void *>,
                      deep_test::variant_alternative_test_helper<deep::core::variant<int, void *, const void *, double>, 2, const void *>,
                      deep_test::variant_alternative_test_helper<deep::core::variant<int, void *, const void *, double>, 3, double>
                  >;

INSTANTIATE_TYPED_TEST_SUITE_P(VATPrefix, VariantAlternativeTest, TestTypes);
