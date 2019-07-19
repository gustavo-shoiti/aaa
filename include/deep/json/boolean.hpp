#ifndef DEEP_JSON_BOOLEAN_HPP_INCLUDED
#define DEEP_JSON_BOOLEAN_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl_ptr.hpp"
#include "deep/core/type_traits.hpp"

#include <utility>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class boolean_impl;

} /* detail */

class value;

class DEEPBASE_JSON_VISIBILITY_CLASS boolean
{
    template <typename T, typename R = void>
    using enable_if_bool = std::enable_if_t<std::is_same<bool, deep::core::remove_cvref_t<T>>::value, R>;

public:
    boolean() noexcept;
    boolean(boolean &&other) noexcept;
    boolean(const boolean &other);
    ~boolean();

    template <typename T, boolean::enable_if_bool<T, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE boolean(T &&v) : boolean()
    {
        this->set_bool(v);
    }

    void swap(boolean &other) noexcept;

    void set_bool(bool b);
    bool get_bool() const noexcept;

    explicit operator bool() const noexcept;
    boolean &operator=(boolean &&other) noexcept;
    boolean &operator=(const boolean &other);
    bool operator==(const boolean &other) const noexcept;
    bool operator!=(const boolean &other) const noexcept;

    template <typename T>
    boolean::enable_if_bool<T, boolean &> operator=(T &&v) {
        this->set_bool(v);
        return *this;
    }

    /*** Comparsion operators ***/
    template <typename T>
    friend DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE boolean::enable_if_bool<T, bool> operator==(const deep::json::boolean &b, T &&v) noexcept {
        return b.get_bool() == v;
    }

    template <typename T>
    friend DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE boolean::enable_if_bool<T, bool> operator!=(const deep::json::boolean &b, T &&v) noexcept {
        return !(b == v);
    }

    template <typename T>
    friend DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE boolean::enable_if_bool<T, bool> operator==(T &&v, const deep::json::boolean &b) noexcept {
        return v == b.get_bool();
    }

    template <typename T>
    friend DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE boolean::enable_if_bool<T, bool> operator!=(T &&v, const deep::json::boolean &b) noexcept {
        return !(v == b);
    }

private:
    friend class deep::json::value;

    deep::core::pimpl_ptr<deep::json::detail::boolean_impl> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

namespace std {

inline void swap(deep::json::boolean &a, deep::json::boolean &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_JSON_BOOLEAN_HPP_INCLUDED */
