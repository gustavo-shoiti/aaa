#ifndef DEEP_JSON_BOOLEAN_HPP_INCLUDED
#define DEEP_JSON_BOOLEAN_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/core/pimpl.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_JSON_VISIBILITY_CLASS boolean
{
    template <typename T, typename R> using enable_boolean_convertion = std::enable_if_t<std::is_same<bool, deep::core::remove_cvref_t<T>>::value, R>;

public:

    boolean();
    boolean(boolean &&other) noexcept;
    boolean(const boolean &other);
    ~boolean();

    template <typename T, boolean::enable_boolean_convertion<T, int> = 0> boolean(T &&value) : boolean()
    {
        this->set_bool(value);
    }

    void set_bool(bool value);
    bool get_bool() const noexcept;

    explicit operator bool();

    bool operator==(const boolean &other);

    template <typename T> boolean::enable_boolean_convertion<T, bool> operator==(T &&value)
    {
        return (this->get_bool() == value);
    }

    bool operator!=(const boolean &other);

    template <typename T> boolean::enable_boolean_convertion<T, bool> operator!=(T &&value)
    {
        return !(this->get_bool() == value);
    }

    boolean &operator=(const boolean &other);
    boolean &operator=(boolean &&other);

    template <typename T> boolean::enable_boolean_convertion<T, bool>& operator=(T &&value)
    {
        this->set_bool(value);
        return *this;
    }

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_BOOLEAN_HPP_INCLUDED */
