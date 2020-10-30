#include "deep/core/type_traits.hpp"

#include "gtest/gtest.h"

TEST(IsInvocableTest, WorksForNonMemberFunction) {
    struct S {};

    using f_ptr = int(*)(double, const char *);
    using f_ref = int(&)(double, const char *);

    EXPECT_TRUE((deep::core::is_invocable<f_ptr, double, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable<f_ref, double, const char *>::value));

    EXPECT_TRUE((deep::core::is_invocable_r<int, f_ptr, double, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<int, f_ref, double, const char *>::value));

    EXPECT_TRUE((deep::core::is_invocable_r<long long int, f_ptr, double, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<long long int, f_ref, double, const char *>::value));

    EXPECT_FALSE((deep::core::is_invocable_r<S, f_ptr, double, const char *>::value));
    EXPECT_FALSE((deep::core::is_invocable_r<S, f_ref, double, const char *>::value));

    EXPECT_TRUE((deep::core::is_invocable<f_ptr, float, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable<f_ref, float, const char *>::value));

    EXPECT_TRUE((deep::core::is_invocable<f_ptr, float, char *>::value));
    EXPECT_TRUE((deep::core::is_invocable<f_ref, float, char *>::value));

    EXPECT_FALSE((deep::core::is_invocable<f_ptr, double, int *>::value));
    EXPECT_FALSE((deep::core::is_invocable<f_ref, double, int *>::value));
}

TEST(IsInvocableTest, WorksForFunctionMember) {
    struct S {};
    struct O {};

    using f_ptr = int(S::*)(double, const char *);

    EXPECT_TRUE((deep::core::is_invocable<f_ptr, S, double, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<int, f_ptr, S, double, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<long long int, f_ptr, S, double, const char *>::value));
    EXPECT_FALSE((deep::core::is_invocable_r<O, f_ptr, S, double, const char *>::value));

    EXPECT_TRUE((deep::core::is_invocable<f_ptr, S, float, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable<f_ptr, S, float, char *>::value));
    EXPECT_FALSE((deep::core::is_invocable<f_ptr, S, double, int *>::value));

    using cf_ptr = int(S:: *)(double, const char *) const;

    EXPECT_TRUE((deep::core::is_invocable<cf_ptr, S, double, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<int, cf_ptr, S, double, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<long long int, cf_ptr, S, double, const char *>::value));
    EXPECT_FALSE((deep::core::is_invocable_r<O, cf_ptr, S, double, const char *>::value));

    EXPECT_TRUE((deep::core::is_invocable<cf_ptr, S, float, const char *>::value));
    EXPECT_TRUE((deep::core::is_invocable<cf_ptr, S, float, char *>::value));
    EXPECT_FALSE((deep::core::is_invocable<cf_ptr, S, double, int *>::value));
}

TEST(IsInvocableTest, WorksForDataMember) {
    struct S {};
    struct O {};

    using m_ptr = int S::*;

    EXPECT_TRUE((deep::core::is_invocable<m_ptr, S>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<int, m_ptr, S>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<long long int, m_ptr, S>::value));
    EXPECT_FALSE((deep::core::is_invocable_r<O, m_ptr, S>::value));
    EXPECT_FALSE((deep::core::is_invocable<m_ptr, S, float>::value));
}

TEST(IsInvocableTest, AllowOnlyValidTypeConversion) {
    struct S0 {};
    struct S1 {};
    struct S2 { S2(const S1 &); };
    struct S3 : S2 { operator S1() const; };

    using f1_ptr = void(*)(S2);
    using f2_ptr = S3(*)();
    using f3_ptr = S3 *(*)();

    EXPECT_TRUE((deep::core::is_invocable<f1_ptr, S1>::value));
    EXPECT_FALSE((deep::core::is_invocable<f1_ptr, S0>::value));

    EXPECT_TRUE((deep::core::is_invocable_r<S1, f2_ptr>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<S2, f2_ptr>::value));
    EXPECT_FALSE((deep::core::is_invocable_r<S0, f2_ptr>::value));

    EXPECT_FALSE((deep::core::is_invocable_r<S1, f3_ptr>::value));
    EXPECT_FALSE((deep::core::is_invocable_r<S1 *, f3_ptr>::value));
    EXPECT_FALSE((deep::core::is_invocable_r<S2, f3_ptr>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<S2 *, f3_ptr>::value));
    EXPECT_FALSE((deep::core::is_invocable_r<S3, f3_ptr>::value));
    EXPECT_TRUE((deep::core::is_invocable_r<S3 *, f3_ptr>::value));
}

TEST(IsInvocableTest, DetectsTheResultTypeCorrectly) {
    struct S {};

    EXPECT_TRUE((std::is_same<void, deep::core::invoke_result_t<void(*)()>>::value));
    EXPECT_TRUE((std::is_same<long int, deep::core::invoke_result_t<long int(&)(const char *), char *>>::value));
    EXPECT_TRUE((std::is_same<double &, deep::core::invoke_result_t<double S::*, S &>>::value));
    EXPECT_TRUE((std::is_same<double &&, deep::core::invoke_result_t<double S::*, S &&>>::value));
    EXPECT_TRUE((std::is_same<float, deep::core::invoke_result_t<float(S::*)(int, int), S, int, int>>::value));
}

TEST(IsInvocableTest, NothrowWorksForCallableObjects)
{
    struct C1 {
        void operator()() & noexcept(true);
        void operator()() && noexcept(false);
        void operator()() const & noexcept(false);
        void operator()() const && noexcept(false);
    };

    struct C2 {
        void operator()() & noexcept(false);
        void operator()() && noexcept(true);
        void operator()() const & noexcept(false);
        void operator()() const && noexcept(false);
    };

    struct C3 {
        void operator()() & noexcept(false);
        void operator()() && noexcept(false);
        void operator()() const & noexcept(true);
        void operator()() const && noexcept(false);
    };

    struct C4 {
        void operator()() & noexcept(false);
        void operator()() && noexcept(false);
        void operator()() const & noexcept(false);
        void operator()() const && noexcept(true);
    };

    EXPECT_TRUE(deep::core::is_nothrow_invocable<C1 &>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<C1 &&>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<const C1 &>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<const C1 &&>::value);

    EXPECT_FALSE(deep::core::is_nothrow_invocable<C2 &>::value);
    EXPECT_TRUE(deep::core::is_nothrow_invocable<C2 &&>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<const C2 &>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<const C2 &&>::value);

    EXPECT_FALSE(deep::core::is_nothrow_invocable<C3 &>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<C3 &&>::value);
    EXPECT_TRUE(deep::core::is_nothrow_invocable<const C3 &>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<const C3 &&>::value);

    EXPECT_FALSE(deep::core::is_nothrow_invocable<C4 &>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<C4 &&>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<const C4 &>::value);
    EXPECT_TRUE(deep::core::is_nothrow_invocable<const C4 &&>::value);
}
