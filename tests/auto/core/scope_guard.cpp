#include "deep/core/scope_guard.hpp"
#include "deep/core/type_traits.hpp"

#include "gtest/gtest.h"

namespace {

struct callable_object
{
    int &n_;

    void operator()() const noexcept {
        n_++;
    }
};

}

TEST(ScopeGuardTest, SupportsLambda)
{
    int call_count = 0;

    {
        auto sg = deep::core::make_scope_guard([&call_count]() { call_count++; });
        EXPECT_EQ(call_count, 0);
    }

    EXPECT_EQ(call_count, 1);

    {
        auto sg = deep::core::make_scope_guard([&call_count]() { call_count++; });
        sg.deactivate();
        EXPECT_EQ(call_count, 1);
    }

    EXPECT_EQ(call_count, 1);
}

TEST(ScopeGuardTest, SupportsCallableObject)
{
    int call_count = 0;

    {
        auto sg = deep::core::make_scope_guard(callable_object{call_count});
        EXPECT_EQ(call_count, 0);
    }

    EXPECT_EQ(call_count, 1);

    callable_object co{call_count};

    {
        auto sg = deep::core::make_scope_guard(co);
        EXPECT_EQ(call_count, 1);
    }

    EXPECT_EQ(call_count, 2);

    {
        auto sg = deep::core::make_scope_guard(co);
        sg.deactivate();
        EXPECT_EQ(call_count, 2);
    }

    EXPECT_EQ(call_count, 2);
}

TEST(ScopeGuardTest, NoexceptSpecificationsAreCorrect)
{
    struct S1 { void operator()() & noexcept(true); };
    struct S2 { void operator()() && noexcept(true); };
    struct S3 { void operator()() const & noexcept(true); };
    struct S4 { void operator()() const && noexcept(true); };
    struct S5 { void operator()() & noexcept(false); };
    struct S6 { void operator()() && noexcept(false); };
    struct S7 { void operator()() const & noexcept(false); };
    struct S8 { void operator()() const && noexcept(false); };

    using SG1 = deep::core::scope_guard<S1 &>;
    using SG2 = deep::core::scope_guard<S2 &&>;
    using SG3 = deep::core::scope_guard<const S3 &>;
    using SG4 = deep::core::scope_guard<const S4 &&>;
    using SG5 = deep::core::scope_guard<S5 &>;
    using SG6 = deep::core::scope_guard<S6 &&>;
    using SG7 = deep::core::scope_guard<const S7 &>;
    using SG8 = deep::core::scope_guard<const S8 &&>;

    EXPECT_TRUE(std::is_nothrow_destructible<SG1>::value);
    EXPECT_TRUE(deep::core::is_nothrow_invocable<SG1>::value);

    EXPECT_TRUE(std::is_nothrow_destructible<SG2>::value);
    EXPECT_TRUE(deep::core::is_nothrow_invocable<SG2>::value);

    EXPECT_TRUE(std::is_nothrow_destructible<SG3>::value);
    EXPECT_TRUE(deep::core::is_nothrow_invocable<SG3>::value);

    EXPECT_TRUE(std::is_nothrow_destructible<SG4>::value);
    EXPECT_TRUE(deep::core::is_nothrow_invocable<SG4>::value);

    EXPECT_FALSE(std::is_nothrow_destructible<SG5>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<SG5>::value);

    EXPECT_FALSE(std::is_nothrow_destructible<SG6>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<SG6>::value);

    EXPECT_FALSE(std::is_nothrow_destructible<SG7>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<SG7>::value);

    EXPECT_FALSE(std::is_nothrow_destructible<SG8>::value);
    EXPECT_FALSE(deep::core::is_nothrow_invocable<SG8>::value);
}

TEST(ScopeGuardTest, MakeScopeGuardRemovesReference)
{
    struct F { void operator()() const noexcept {}; };

    EXPECT_TRUE((std::is_same<decltype(deep::core::make_scope_guard(std::declval<F>())), deep::core::scope_guard<F>>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::make_scope_guard(std::declval<F &>())), deep::core::scope_guard<F>>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::make_scope_guard(std::declval<const F &>())), deep::core::scope_guard<F>>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::make_scope_guard(std::declval<F &&>())), deep::core::scope_guard<F>>::value));
    EXPECT_TRUE((std::is_same<decltype(deep::core::make_scope_guard(std::declval<const F &&>())), deep::core::scope_guard<F>>::value));
}
