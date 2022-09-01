#include "deep/core/expected.hpp"
#include "deep/core/type_traits.hpp"

#include "gtest/gtest.h"

#include <string>

/* FIXME: test default constructor */
/* FIXME: test copy constructor (specially if it is trivial) */
/* FIXME: test move constructor (specially if it is trivial) */
/* FIXME: test converting copy constructor */
/* FIXME: test converting move constructor */
/* FIXME: test value constructor */
/* FIXME: test converting unexpected constructor */
/* FIXME: test in_place_t constructors */
/* FIXME: test unexpect_t constructors */
/* FIXME: test move assignment */
/* FIXME: test copy assignment */
/* FIXME: test value assignment */
/* FIXME: test converting unexpected assignment */
/* FIXME: test emplace methods */
/* FIXME: test swap */
/* FIXME: test all observers */
/* FIXME: test comparison operators */
/* FIXME: test or_else */

namespace {
namespace expected_test {

enum class special_member_availability {
    not_available,
    available,
    available_and_trivial
};

template <int Dummy, expected_test::special_member_availability A> struct default_constructor_t;
template <int Dummy, expected_test::special_member_availability A> struct move_constructor_t;
template <int Dummy, expected_test::special_member_availability A> struct copy_constructor_t;
template <int Dummy, expected_test::special_member_availability A> struct destructor_t;
template <int Dummy, expected_test::special_member_availability A> struct move_assignment_t;
template <int Dummy, expected_test::special_member_availability A> struct copy_assignment_t;

#define DEFINE_SPECIALIZATION(_m_Member, _m_Availability, _m_DC, _m_MC, _m_CC, _m_D, _m_MA, _m_CA) \
    template <int Dummy>                                                                           \
    struct _m_Member<Dummy, expected_test::special_member_availability::_m_Availability> {         \
        _m_Member() _m_DC;                                                                         \
        _m_Member(_m_Member &&) _m_MC;                                                             \
        _m_Member(const _m_Member &) _m_CC;                                                        \
        ~_m_Member() _m_D;                                                                         \
                                                                                                   \
        _m_Member &operator=(_m_Member &&) _m_MA;                                                  \
        _m_Member &operator=(const _m_Member &) _m_CA;                                             \
    }

DEFINE_SPECIALIZATION(default_constructor_t, not_available        , = delete , = default, = default, = default, = default, = default);
DEFINE_SPECIALIZATION(default_constructor_t, available            , {}       , = default, = default, = default, = default, = default);
DEFINE_SPECIALIZATION(default_constructor_t, available_and_trivial, = default, = default, = default, = default, = default, = default);

DEFINE_SPECIALIZATION(move_constructor_t, not_available        , = default, = delete , = default, = default, = default, = default);
DEFINE_SPECIALIZATION(move_constructor_t, available            , = default, {}       , = default, = default, = default, = default);
DEFINE_SPECIALIZATION(move_constructor_t, available_and_trivial, = default, = default, = default, = default, = default, = default);

DEFINE_SPECIALIZATION(copy_constructor_t, not_available        , = default, = default, = delete , = default, = default, = default);
DEFINE_SPECIALIZATION(copy_constructor_t, available            , = default, = default, {}       , = default, = default, = default);
DEFINE_SPECIALIZATION(copy_constructor_t, available_and_trivial, = default, = default, = default, = default, = default, = default);

DEFINE_SPECIALIZATION(destructor_t, not_available        , = default, = default, = default, = delete , = default, = default);
DEFINE_SPECIALIZATION(destructor_t, available            , = default, = default, = default, {}       , = default, = default);
DEFINE_SPECIALIZATION(destructor_t, available_and_trivial, = default, = default, = default, = default, = default, = default);

DEFINE_SPECIALIZATION(move_assignment_t, not_available        , = default, = default, = default, = default, = delete         , = default);
DEFINE_SPECIALIZATION(move_assignment_t, available            , = default, = default, = default, = default, { return *this; }, = default);
DEFINE_SPECIALIZATION(move_assignment_t, available_and_trivial, = default, = default, = default, = default, = default        , = default);

DEFINE_SPECIALIZATION(copy_assignment_t, not_available        , = default, = default, = default, = default, = default, = delete         );
DEFINE_SPECIALIZATION(copy_assignment_t, available            , = default, = default, = default, = default, = default, { return *this; });
DEFINE_SPECIALIZATION(copy_assignment_t, available_and_trivial, = default, = default, = default, = default, = default, = default        );

#undef DEFINE_SPECIALIZATION

static_assert(!std::is_default_constructible<default_constructor_t<0, special_member_availability::not_available>>::value, "");
static_assert(std::is_default_constructible<default_constructor_t<0, special_member_availability::available>>::value, "");
static_assert(std::is_trivially_default_constructible<default_constructor_t<0, special_member_availability::available_and_trivial>>::value, "");

static_assert(!std::is_move_constructible<move_constructor_t<0, special_member_availability::not_available>>::value, "");
static_assert(std::is_move_constructible<move_constructor_t<0, special_member_availability::available>>::value, "");
static_assert(std::is_trivially_move_constructible<move_constructor_t<0, special_member_availability::available_and_trivial>>::value, "");

static_assert(!std::is_copy_constructible<copy_constructor_t<0, special_member_availability::not_available>>::value, "");
static_assert(std::is_copy_constructible<copy_constructor_t<0, special_member_availability::available>>::value, "");
static_assert(std::is_trivially_copy_constructible<copy_constructor_t<0, special_member_availability::available_and_trivial>>::value, "");

static_assert(!std::is_destructible<destructor_t<0, special_member_availability::not_available>>::value, "");
static_assert(std::is_destructible<destructor_t<0, special_member_availability::available>>::value, "");
static_assert(std::is_trivially_destructible<destructor_t<0, special_member_availability::available_and_trivial>>::value, "");

static_assert(!std::is_move_assignable<move_assignment_t<0, special_member_availability::not_available>>::value, "");
static_assert(std::is_move_assignable<move_assignment_t<0, special_member_availability::available>>::value, "");
static_assert(std::is_trivially_move_assignable<move_assignment_t<0, special_member_availability::available_and_trivial>>::value, "");

static_assert(!std::is_copy_assignable<copy_assignment_t<0, special_member_availability::not_available>>::value, "");
static_assert(std::is_copy_assignable<copy_assignment_t<0, special_member_availability::available>>::value, "");
static_assert(std::is_trivially_copy_assignable<copy_assignment_t<0, special_member_availability::available_and_trivial>>::value, "");

}
}

TEST(ExpectedTest, DefaultConstructorIsCorrectlyDefined)
{
    using value01_t = expected_test::default_constructor_t<0, expected_test::special_member_availability::not_available>;
    using value02_t = expected_test::default_constructor_t<1, expected_test::special_member_availability::available>;
    using value03_t = expected_test::default_constructor_t<2, expected_test::special_member_availability::available_and_trivial>;
    using error01_t = expected_test::default_constructor_t<3, expected_test::special_member_availability::not_available>;
    using error02_t = expected_test::default_constructor_t<4, expected_test::special_member_availability::available>;
    using error03_t = expected_test::default_constructor_t<5, expected_test::special_member_availability::available_and_trivial>;

    EXPECT_FALSE((std::is_default_constructible<deep::core::expected<value01_t, error01_t>>::value));
    EXPECT_FALSE((std::is_default_constructible<deep::core::expected<value01_t, error02_t>>::value));
    EXPECT_FALSE((std::is_default_constructible<deep::core::expected<value01_t, error03_t>>::value));

    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<value02_t, error01_t>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<value02_t, error02_t>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<value02_t, error03_t>>::value));

    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<value03_t, error01_t>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<value03_t, error02_t>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<value03_t, error03_t>>::value));

    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<void, error01_t>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<void, error02_t>>::value));
    EXPECT_TRUE((std::is_default_constructible<deep::core::expected<void, error03_t>>::value));
}

TEST(ExpectedTest, CopyConstructorIsCorrectlyDefined)
{
    using value01_t = expected_test::copy_constructor_t<0, expected_test::special_member_availability::not_available>;
    using value02_t = expected_test::copy_constructor_t<1, expected_test::special_member_availability::available>;
    using value03_t = expected_test::copy_constructor_t<2, expected_test::special_member_availability::available_and_trivial>;
    using error01_t = expected_test::copy_constructor_t<3, expected_test::special_member_availability::not_available>;
    using error02_t = expected_test::copy_constructor_t<4, expected_test::special_member_availability::available>;
    using error03_t = expected_test::copy_constructor_t<5, expected_test::special_member_availability::available_and_trivial>;

    EXPECT_FALSE((std::is_copy_constructible<deep::core::expected<value01_t, error01_t>>::value));
    EXPECT_FALSE((std::is_copy_constructible<deep::core::expected<value01_t, error02_t>>::value));
    EXPECT_FALSE((std::is_copy_constructible<deep::core::expected<value01_t, error03_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<value01_t, error01_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<value01_t, error02_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<value01_t, error03_t>>::value));

    EXPECT_FALSE((std::is_copy_constructible<deep::core::expected<value02_t, error01_t>>::value));
    EXPECT_TRUE((std::is_copy_constructible<deep::core::expected<value02_t, error02_t>>::value));
    EXPECT_TRUE((std::is_copy_constructible<deep::core::expected<value02_t, error03_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<value02_t, error01_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<value02_t, error02_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<value02_t, error03_t>>::value));

    EXPECT_FALSE((std::is_copy_constructible<deep::core::expected<value03_t, error01_t>>::value));
    EXPECT_TRUE((std::is_copy_constructible<deep::core::expected<value03_t, error02_t>>::value));
    EXPECT_TRUE((std::is_copy_constructible<deep::core::expected<value03_t, error03_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<value03_t, error01_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<value03_t, error02_t>>::value));
    EXPECT_TRUE((std::is_trivially_copy_constructible<deep::core::expected<value03_t, error03_t>>::value));

    EXPECT_FALSE((std::is_copy_constructible<deep::core::expected<void, error01_t>>::value));
    EXPECT_TRUE((std::is_copy_constructible<deep::core::expected<void, error02_t>>::value));
    EXPECT_TRUE((std::is_copy_constructible<deep::core::expected<void, error03_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<void, error01_t>>::value));
    EXPECT_FALSE((std::is_trivially_copy_constructible<deep::core::expected<void, error02_t>>::value));
    EXPECT_TRUE((std::is_trivially_copy_constructible<deep::core::expected<void, error03_t>>::value));
}

TEST(ExpectedTest, MoveConstructorIsCorrectlyDefined)
{
    struct value01_t : expected_test::move_constructor_t<0, expected_test::special_member_availability::not_available>,
                       expected_test::copy_constructor_t<0, expected_test::special_member_availability::not_available>
    {
    };

    struct value02_t : expected_test::move_constructor_t<1, expected_test::special_member_availability::available>,
                       expected_test::copy_constructor_t<1, expected_test::special_member_availability::not_available>
    {
    };

    struct value03_t : expected_test::move_constructor_t<2, expected_test::special_member_availability::available_and_trivial>,
                       expected_test::copy_constructor_t<2, expected_test::special_member_availability::not_available>
    {
    };

    struct error01_t : expected_test::move_constructor_t<3, expected_test::special_member_availability::not_available>,
                       expected_test::copy_constructor_t<0, expected_test::special_member_availability::not_available>
    {
    };

    struct error02_t : expected_test::move_constructor_t<4, expected_test::special_member_availability::available>,
                       expected_test::copy_constructor_t<0, expected_test::special_member_availability::not_available>
    {
    };

    struct error03_t : expected_test::move_constructor_t<5, expected_test::special_member_availability::available_and_trivial>,
                       expected_test::copy_constructor_t<0, expected_test::special_member_availability::not_available>
    {
    };

    EXPECT_FALSE((std::is_move_constructible<deep::core::expected<value01_t, error01_t>>::value));
    EXPECT_FALSE((std::is_move_constructible<deep::core::expected<value01_t, error02_t>>::value));
    EXPECT_FALSE((std::is_move_constructible<deep::core::expected<value01_t, error03_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<value01_t, error01_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<value01_t, error02_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<value01_t, error03_t>>::value));

    EXPECT_FALSE((std::is_move_constructible<deep::core::expected<value02_t, error01_t>>::value));
    EXPECT_TRUE((std::is_move_constructible<deep::core::expected<value02_t, error02_t>>::value));
    EXPECT_TRUE((std::is_move_constructible<deep::core::expected<value02_t, error03_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<value02_t, error01_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<value02_t, error02_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<value02_t, error03_t>>::value));

    EXPECT_FALSE((std::is_move_constructible<deep::core::expected<value03_t, error01_t>>::value));
    EXPECT_TRUE((std::is_move_constructible<deep::core::expected<value03_t, error02_t>>::value));
    EXPECT_TRUE((std::is_move_constructible<deep::core::expected<value03_t, error03_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<value03_t, error01_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<value03_t, error02_t>>::value));
    EXPECT_TRUE((std::is_trivially_move_constructible<deep::core::expected<value03_t, error03_t>>::value));

    EXPECT_FALSE((std::is_move_constructible<deep::core::expected<void, error01_t>>::value));
    EXPECT_TRUE((std::is_move_constructible<deep::core::expected<void, error02_t>>::value));
    EXPECT_TRUE((std::is_move_constructible<deep::core::expected<void, error03_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<void, error01_t>>::value));
    EXPECT_FALSE((std::is_trivially_move_constructible<deep::core::expected<void, error02_t>>::value));
    EXPECT_TRUE((std::is_trivially_move_constructible<deep::core::expected<void, error03_t>>::value));
}

TEST(ExpectedTest, DestructorIsCorrectlyDefined)
{
    using value01_t = expected_test::destructor_t<0, expected_test::special_member_availability::available>;
    using value02_t = expected_test::destructor_t<1, expected_test::special_member_availability::available_and_trivial>;
    using error01_t = expected_test::destructor_t<2, expected_test::special_member_availability::available>;
    using error02_t = expected_test::destructor_t<3, expected_test::special_member_availability::available_and_trivial>;

    EXPECT_FALSE((std::is_trivially_destructible<deep::core::expected<value01_t, error01_t>>::value));
    EXPECT_FALSE((std::is_trivially_destructible<deep::core::expected<value01_t, error02_t>>::value));
    EXPECT_FALSE((std::is_trivially_destructible<deep::core::expected<value02_t, error01_t>>::value));
    EXPECT_TRUE((std::is_trivially_destructible<deep::core::expected<value02_t, error02_t>>::value));
}

TEST(ExpectedTest, MonadicAndThenWithValueStored)
{
    deep::core::expected<const char *, int> e1{"abcdef"};

    auto e2 = e1.and_then([](const char *str) {
        return deep::core::expected<std::string, int>(str);
    });

    EXPECT_TRUE(e2.has_value());
    EXPECT_EQ(e2.value(), e1.value());

    deep::core::expected<void, int> e3;

    auto e4 = e3.and_then([]() {
        return deep::core::expected<std::string, int>();
    });

    EXPECT_TRUE(e4.has_value());
    EXPECT_TRUE(e4.value().empty());
}

TEST(ExpectedTest, MonadicAndThenWithErrorStored)
{
    deep::core::expected<const char *, int> e1{deep::core::unexpect_t{}, -1};

    auto e2 = e1.and_then([](const char *str) {
        return deep::core::expected<std::string, int>(str);
    });

    EXPECT_FALSE(e2.has_value());
    EXPECT_EQ(e2.error(), e1.error());

    deep::core::expected<void, int> e3{deep::core::unexpect_t{}, -99};

    auto e4 = e3.and_then([]() {
        return deep::core::expected<std::string, int>();
    });

    EXPECT_FALSE(e4.has_value());
    EXPECT_EQ(e4.error(), e3.error());
}

TEST(ExpectedTest, MonadicAndThenForwardsTheCorrectReferenceType)
{
    struct S {};
    deep::core::expected<S, std::string> e1;
    const deep::core::expected<S, std::string> e2;

    e1.and_then([](S &){ return deep::core::expected<void, std::string>{}; });
    e1.and_then([](auto &&v) {
        EXPECT_TRUE((std::is_same<S &, decltype(v)>::value));
        return deep::core::expected<void, std::string>{};
    });

    e2.and_then([](const S &) { return deep::core::expected<void, std::string>{}; });
    e2.and_then([](auto &&v) {
        EXPECT_TRUE((std::is_same<const S &, decltype(v)>::value));
        return deep::core::expected<void, std::string>{};
    });

    static_cast<deep::core::expected<S, std::string> &&>(e1).and_then([](S &&) { return deep::core::expected<void, std::string>{}; });
    static_cast<deep::core::expected<S, std::string> &&>(e1).and_then([](auto &&v) {
        EXPECT_TRUE((std::is_same<S &&, decltype(v)>::value));
        return deep::core::expected<void, std::string>{};
    });

    static_cast<const deep::core::expected<S, std::string> &&>(e1).and_then([](const S &&) { return deep::core::expected<void, std::string>{}; });
    static_cast<const deep::core::expected<S, std::string> &&>(e2).and_then([](auto &&v) {
        EXPECT_TRUE((std::is_same<const S &&, decltype(v)>::value));
        return deep::core::expected<void, std::string>{};
    });
}

TEST(ExpectedTest, MonadicTransformWithValueStored)
{
    deep::core::expected<const char *, int> e1{"test"};

    auto e2 = e1.transform([](const char *) {});
    auto e3 = e1.transform([](const char *str) { return std::string(str) + " :D"; });

    EXPECT_TRUE(e2.has_value());
    EXPECT_TRUE((std::is_same<decltype(e2), deep::core::expected<void, int>>::value));

    EXPECT_TRUE(e3.has_value());
    EXPECT_TRUE((std::is_same<decltype(e3), deep::core::expected<std::string, int>>::value));
    EXPECT_EQ(e3.value(), "test :D");

    deep::core::expected<void, int> e4;

    auto e5 = e4.transform([](){});
    auto e6 = e4.transform([](){ return std::string(":D"); });

    EXPECT_TRUE(e5.has_value());
    EXPECT_TRUE((std::is_same<decltype(e5), deep::core::expected<void, int>>::value));

    EXPECT_TRUE(e6.has_value());
    EXPECT_TRUE((std::is_same<decltype(e6), deep::core::expected<std::string, int>>::value));
    EXPECT_EQ(e6.value(), ":D");
}

TEST(ExpectedTest, MonadicTransformWithErrorStored)
{
    deep::core::expected<const char *, int> e1{deep::core::unexpect_t{}, -1};

    auto e2 = e1.transform([](const char *) {});
    auto e3 = e1.transform([](const char *str) { return std::string(str); });

    EXPECT_FALSE(e2.has_value());
    EXPECT_TRUE((std::is_same<decltype(e2), deep::core::expected<void, int>>::value));
    EXPECT_EQ(e2.error(), e1.error());

    EXPECT_FALSE(e3.has_value());
    EXPECT_TRUE((std::is_same<decltype(e3), deep::core::expected<std::string, int>>::value));
    EXPECT_EQ(e3.error(), e1.error());

    deep::core::expected<void, int> e4{deep::core::unexpect_t{}, 42};

    auto e5 = e4.transform([](){});
    auto e6 = e4.transform([](){ return std::string(":D"); });

    EXPECT_FALSE(e5.has_value());
    EXPECT_TRUE((std::is_same<decltype(e5), deep::core::expected<void, int>>::value));

    EXPECT_FALSE(e6.has_value());
    EXPECT_TRUE((std::is_same<decltype(e6), deep::core::expected<std::string, int>>::value));
    EXPECT_EQ(e6.error(), e4.error());
}

TEST(ExpectedTest, MonadicTransformForwardsTheCorrectReferenceType)
{
    struct S {};
    deep::core::expected<S, std::string> e1;
    const deep::core::expected<S, std::string> e2;

    e1.transform([](S &) {});
    e1.transform([](auto &&v) { EXPECT_TRUE((std::is_same<S &, decltype(v)>::value)); });
    e1.transform([](S &) { return 0; });
    e1.transform([](auto &&v) { EXPECT_TRUE((std::is_same<S &, decltype(v)>::value)); return 0; });

    e2.transform([](const S &) {});
    e2.transform([](auto &&v) { EXPECT_TRUE((std::is_same<const S &, decltype(v)>::value)); });
    e2.transform([](const S &) { return 0; });
    e2.transform([](auto &&v) { EXPECT_TRUE((std::is_same<const S &, decltype(v)>::value)); return 0; });

    static_cast<deep::core::expected<S, std::string> &&>(e1).transform([](S &&) {});
    static_cast<deep::core::expected<S, std::string> &&>(e1).transform([](auto &&v) { EXPECT_TRUE((std::is_same<S &&, decltype(v)>::value)); });
    static_cast<deep::core::expected<S, std::string> &&>(e1).transform([](S &&) { return 0; });
    static_cast<deep::core::expected<S, std::string> &&>(e1).transform([](auto &&v) { EXPECT_TRUE((std::is_same<S &&, decltype(v)>::value)); return 0; });

    static_cast<const deep::core::expected<S, std::string> &&>(e1).transform([](const S &&) {});
    static_cast<const deep::core::expected<S, std::string> &&>(e2).transform([](auto &&v) { EXPECT_TRUE((std::is_same<const S &&, decltype(v)>::value)); });
    static_cast<const deep::core::expected<S, std::string> &&>(e1).transform([](const S &&) { return 0; });
    static_cast<const deep::core::expected<S, std::string> &&>(e2).transform([](auto &&v) { EXPECT_TRUE((std::is_same<const S &&, decltype(v)>::value)); return 0; });
}

TEST(ExpectedTest, MonadicTransformErrorWithValueStored)
{
    deep::core::expected<const char *, int> e1{"test"};

    auto e2 = e1.transform_error([](int n) { return n * 2.0; });

    EXPECT_TRUE(e2.has_value());
    EXPECT_TRUE((std::is_same<decltype(e2), deep::core::expected<const char *, double>>::value));
    EXPECT_EQ(e2.value(), "test");

    deep::core::expected<void, int> e3;

    auto e4 = e3.transform_error([](int n){ return std::to_string(n); });

    EXPECT_TRUE(e4.has_value());
    EXPECT_TRUE((std::is_same<decltype(e4), deep::core::expected<void, std::string>>::value));
}

TEST(ExpectedTest, MonadicTransformErrorWithErrorStored)
{
    deep::core::expected<const char *, int> e1{deep::core::unexpect_t{}, -1};

    auto e2 = e1.transform_error([](int n) { return static_cast<long long int>(n) + 10; });

    EXPECT_FALSE(e2.has_value());
    EXPECT_TRUE((std::is_same<decltype(e2), deep::core::expected<const char *, long long int>>::value));
    EXPECT_EQ(e2.error(), e1.error() + 10);

    deep::core::expected<void, int> e3{deep::core::unexpect_t{}, 42};

    auto e4 = e3.transform_error([](int n){ return n; });

    EXPECT_FALSE(e4.has_value());
    EXPECT_TRUE((std::is_same<decltype(e4), deep::core::expected<void, int>>::value));
    EXPECT_EQ(e4.error(), e3.error());
}

TEST(ExpectedTest, MonadicTransformErrorForwardsTheCorrectReferenceType)
{
    struct S {};
    struct E {};
    deep::core::expected<S, E> e1;
    const deep::core::expected<S, E> e2;

    e1.transform_error([](E &) { return 0; });
    e1.transform_error([](auto &&v) { EXPECT_TRUE((std::is_same<E &, decltype(v)>::value)); return 0; });

    e2.transform_error([](const E &) { return 0; });
    e2.transform_error([](auto &&v) { EXPECT_TRUE((std::is_same<const E &, decltype(v)>::value)); return 0; });

    static_cast<deep::core::expected<S, E> &&>(e1).transform_error([](E &&) { return 0; });
    static_cast<deep::core::expected<S, E> &&>(e1).transform_error([](auto &&v) { EXPECT_TRUE((std::is_same<E &&, decltype(v)>::value)); return 0; });

    static_cast<const deep::core::expected<S, E> &&>(e1).transform_error([](const E &&) { return 0; });
    static_cast<const deep::core::expected<S, E> &&>(e2).transform_error([](auto &&v) { EXPECT_TRUE((std::is_same<const E &&, decltype(v)>::value)); return 0; });
}
