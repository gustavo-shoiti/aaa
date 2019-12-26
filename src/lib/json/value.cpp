#include "deep/json/value.hpp"
#include "deep/json/null.hpp"
#include "deep/json/detail/value_data.hpp"
#include "deep/json/detail/boolean_data.hpp"
#include "deep/json/detail/array_data.hpp"
#include "deep/json/detail/number_data.hpp"
#include "deep/json/detail/string_data.hpp"
#include "deep/json/detail/object_data.hpp"

namespace {

static deep::json::detail::array_data   s_json_value_shared_array;
static deep::json::detail::boolean_data s_json_value_shared_boolean;
static deep::json::detail::number_data  s_json_value_shared_number;
static deep::json::detail::string_data  s_json_value_shared_string;
static deep::json::detail::object_data  s_json_value_shared_object;

bool json_value_is_static_data(const deep::json::detail::value_data *d)
{
    return d == &s_json_value_shared_array   ||
           d == &s_json_value_shared_boolean ||
           d == &s_json_value_shared_number  ||
           d == &s_json_value_shared_string  ||
           d == &s_json_value_shared_object;
}

template <typename Value, typename Func>
std::enable_if_t<
    std::is_same<
        deep::core::remove_cvref_t<Value>,
        deep::json::value
    >::value
> json_value_execute_based_on_type(Value &&v, Func &&f)
{
    auto &d = deep::core::pimpl::get(&v);

    if(d == nullptr)
        return;

    const bool is_static_data = json_value_is_static_data(d);

    switch(d->get_type()) {
    case deep::json::value_type::boolean:
        std::forward<Func>(f)(reinterpret_cast<deep::core::copy_cvref_t<deep::json::detail::boolean_data *, Value &&>>(d), is_static_data);
        break;

    case deep::json::value_type::number:
        std::forward<Func>(f)(reinterpret_cast<deep::core::copy_cvref_t<deep::json::detail::number_data *, Value &&>>(d), is_static_data);
        break;

    case deep::json::value_type::string:
        std::forward<Func>(f)(reinterpret_cast<deep::core::copy_cvref_t<deep::json::detail::string_data *, Value &&>>(d), is_static_data);
        break;

    case deep::json::value_type::array:
        std::forward<Func>(f)(reinterpret_cast<deep::core::copy_cvref_t<deep::json::detail::array_data *, Value &&>>(d), is_static_data);
        break;

    case deep::json::value_type::object:
        std::forward<Func>(f)(reinterpret_cast<deep::core::copy_cvref_t<deep::json::detail::object_data *, Value &&>>(d), is_static_data);
        break;

    case deep::json::value_type::null:
        /* FIXME: set error */
        break;
    }
}

template <typename T>
void json_value_converting_move_constructor_impl(deep::json::detail::value_data *&d, deep::core::propagate_const<T *> &other_d,  T *fallback_d)
{
    if(other_d != nullptr) {
        d = other_d.get();
        other_d = nullptr;
    } else {
        d = fallback_d;
    }
}

template <typename T>
void json_value_converting_copy_constructor_impl(deep::json::detail::value_data *&d, const deep::core::propagate_const<T *> &other_d, T *fallback_d)
{
    if(other_d != nullptr) {
        d = new T(*other_d);
    } else {
        d = fallback_d;
    }
}

template <typename T>
deep::json::value &json_value_assignment_impl(deep::json::value *v, T &&o)
{
    deep::json::value(std::forward<T>(o)).swap(*v);
    return *v;
}

template <typename T>
struct json_value_to_specific_type_worker {
    T t_;

    template <typename U>
    std::enable_if_t<
        std::is_same<
            deep::core::remove_cvref_t<decltype(*deep::core::pimpl::get(std::declval<T *>()))>,
            deep::core::remove_cvref_t<U>
        >::value
    > operator()(U *d, bool) { deep::core::pimpl::get(&this->t_) = new std::remove_cv_t<U>(*d); }

    template <typename U>
    std::enable_if_t<
        !std::is_same<
            deep::core::remove_cvref_t<decltype(*deep::core::pimpl::get(std::declval<T *>()))>,
            deep::core::remove_cvref_t<U>
        >::value
    > operator()(U *, bool) {}
};

template <typename T>
T json_value_to_specific_type_impl(const deep::json::value &v)
{
    json_value_to_specific_type_worker<T> c;

    json_value_execute_based_on_type(v, c);

    return c.t_;
}

}

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::value::pimpl_allocator_type 
{
    using private_type = deep::json::detail::value_data *;

    constexpr static auto &get_storage(deep::json::value *v) noexcept {
        return v->impl_;
    }

    constexpr static const auto &get_storage(const deep::json::value *v) noexcept {
        return v->impl_;
    }
};

deep::json::value::value() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::value *>(), nullptr)))
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::json::value::value(deep::json::value &&other) noexcept
    : value()
{
    this->swap(other);
}

deep::json::value::value(const deep::json::value &other)
    : value()
{
    json_value_execute_based_on_type(other, [this](auto &&other_d, bool) {
        deep::core::pimpl::get(this) = new deep::core::remove_cvref_t<decltype(*other_d)>(*other_d);
    });
}

deep::json::value::value(deep::json::null &&) noexcept
    : value()
{
}

deep::json::value::value(const deep::json::null &)
    : value()
{
}

deep::json::value::value(deep::json::boolean &&b) noexcept
    : value()
{
    json_value_converting_move_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&b), &s_json_value_shared_boolean);
}

deep::json::value::value(const deep::json::boolean &b)
    : value()
{
    json_value_converting_copy_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&b), &s_json_value_shared_boolean);
}

deep::json::value::value(deep::json::number &&n) noexcept
{
    json_value_converting_move_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&n), &s_json_value_shared_number);
}

deep::json::value::value(const deep::json::number &n)
{
    json_value_converting_copy_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&n), &s_json_value_shared_number);
}

deep::json::value::value(deep::json::string &&s) noexcept
{
    json_value_converting_move_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&s), &s_json_value_shared_string);
}

deep::json::value::value(const deep::json::string &s)
{
    json_value_converting_copy_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&s), &s_json_value_shared_string);
}

deep::json::value::value(deep::json::array &&a) noexcept
{
    json_value_converting_move_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&a), &s_json_value_shared_array);
}

deep::json::value::value(const deep::json::array &a)
{
    json_value_converting_copy_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&a), &s_json_value_shared_array);
}

deep::json::value::value(deep::json::object &&o) noexcept
{
    json_value_converting_move_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&o), &s_json_value_shared_object);
}

deep::json::value::value(const deep::json::object &o)
{
    json_value_converting_copy_constructor_impl(deep::core::pimpl::get(this), deep::core::pimpl::get(&o), &s_json_value_shared_object);
}

deep::json::value::~value()
{
    json_value_execute_based_on_type(*this, [](auto &&d, bool is_static_data) {
        if(!is_static_data)
            delete d;

        d = nullptr;
    });

    deep::core::pimpl::destruct_on(this);
}

void deep::json::value::swap(deep::json::value &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::json::value_type deep::json::value::get_type() const noexcept
{
    auto *d = deep::core::pimpl::get(this);

    if(d == nullptr)
        return deep::json::value_type::null;

    return d->get_type();
}

deep::json::null deep::json::value::to_null() const
{
    return {};
}

deep::json::boolean deep::json::value::to_boolean() const
{
    return json_value_to_specific_type_impl<deep::json::boolean>(*this);
}

deep::json::number deep::json::value::to_number() const
{
    return json_value_to_specific_type_impl<deep::json::number>(*this);
}

deep::json::string deep::json::value::to_string() const
{
    return json_value_to_specific_type_impl<deep::json::string>(*this);
}

deep::json::array deep::json::value::to_array() const
{
    return json_value_to_specific_type_impl<deep::json::array>(*this);
}

deep::json::object deep::json::value::to_object() const
{
    return json_value_to_specific_type_impl<deep::json::object>(*this);
}

deep::json::value &deep::json::value::operator=(deep::json::value &&other) noexcept
{
    return json_value_assignment_impl(this, std::move(other));
}

deep::json::value &deep::json::value::operator=(const deep::json::value &other)
{
    return json_value_assignment_impl(this, other);
}

deep::json::value &deep::json::value::operator=(deep::json::null &&n) noexcept
{
    return json_value_assignment_impl(this, std::move(n));
}

deep::json::value &deep::json::value::operator=(const deep::json::null &n)
{
    return json_value_assignment_impl(this, n);
}

deep::json::value &deep::json::value::operator=(deep::json::boolean &&b) noexcept
{
    return json_value_assignment_impl(this, std::move(b));
}

deep::json::value &deep::json::value::operator=(const deep::json::boolean &b)
{
    return json_value_assignment_impl(this, b);
}

deep::json::value &deep::json::value::operator=(deep::json::number &&n) noexcept
{
    return json_value_assignment_impl(this, std::move(n));
}

deep::json::value &deep::json::value::operator=(const deep::json::number &n)
{
    return json_value_assignment_impl(this, n);
}

deep::json::value &deep::json::value::operator=(deep::json::string &&s) noexcept
{
    return json_value_assignment_impl(this, std::move(s));
}

deep::json::value &deep::json::value::operator=(const deep::json::string &s)
{
    return json_value_assignment_impl(this, s);
}

deep::json::value &deep::json::value::operator=(deep::json::array &&a) noexcept
{
    return json_value_assignment_impl(this, std::move(a));
}

deep::json::value &deep::json::value::operator=(const deep::json::array &a)
{
    return json_value_assignment_impl(this, a);
}

deep::json::value &deep::json::value::operator=(deep::json::object &&o) noexcept
{
    return json_value_assignment_impl(this, std::move(o));
}

deep::json::value &deep::json::value::operator=(const deep::json::object &o)
{
    return json_value_assignment_impl(this, o);
}

deep::json::value *deep::json::begin(deep::json::array &a) noexcept
{
    if(a.is_empty())
        return nullptr;

    return a.get_data();
}

const deep::json::value *deep::json::begin(const deep::json::array &a) noexcept
{
    if(a.is_empty())
        return nullptr;

    return a.get_data();
}

deep::json::value *deep::json::end(deep::json::array &a) noexcept
{
    if(a.is_empty())
        return nullptr;

    return a.get_data() + a.get_size();
}

const deep::json::value *deep::json::end(const deep::json::array &a) noexcept
{
    if(a.is_empty())
        return nullptr;

    return a.get_data() + a.get_size();
}
