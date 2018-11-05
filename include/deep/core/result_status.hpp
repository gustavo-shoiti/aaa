#ifndef DEEP_CORE_RESULTSTATUS_HPP_INCLUDED
#define DEEP_CORE_RESULTSTATUS_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/result_category.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/pimpl.hpp"

#include <string>
#include <unordered_map>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct not_a_result_category {};

} /* detail */

template <typename T>
struct result_category_for_enum
{
    static deep::core::detail::not_a_result_category get(const T &) noexcept; /* visibility ??? */
};

template <typename T>
struct result_status_can_be_constructed
{
    static constexpr bool value = false;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_TEMPLATECLASSINSTANCIATION result_status_traits
{
private:
    using enum_type = deep::core::remove_cvref_t<T>;

    static constexpr bool is_enum() noexcept {
        return std::is_enum<enum_type>::value;
    }

    static constexpr bool has_an_associated_category() noexcept {
        return result_status_traits::is_enum() && !std::is_same<
                                                       deep::core::detail::not_a_result_category,
                                                       deep::core::remove_cvref_t<decltype(deep::core::result_category_for_enum<enum_type>::get(std::declval<enum_type>()))>
                                                   >::value;
    }

public:
    static constexpr bool is_comparable = result_status_traits::has_an_associated_category();
    static constexpr bool is_constructible = result_status_traits::has_an_associated_category() && deep::core::result_status_can_be_constructed<enum_type>::value;
};

class DEEPBASE_CORE_VISIBILITY_CLASS result_status final
{
public:
    result_status() noexcept;
    result_status(result_status &&other) noexcept;
    result_status(const result_status &other);
    ~result_status();

    void reset() noexcept;
    void swap(result_status &other) noexcept;

    bool has_failed() const noexcept;
    bool has_succedded() const noexcept;
    int get_value() const noexcept;
    const deep::core::result_category &get_category() const noexcept;
    std::string get_message() const;

    void set_severity(deep::core::result_severity s) noexcept;
    deep::core::result_severity get_severity() const noexcept;

    void set_argument(const std::string &name, const std::string &value);
    void set_arguments(const std::unordered_map<std::string, std::string> &args);
    std::unordered_map<std::string, std::string> get_arguments() const;
    std::string get_argument_value(const std::string &name) const;

    result_status &operator=(result_status &&other) noexcept;
    result_status &operator=(const result_status &other);

    template <typename E, std::enable_if_t<deep::core::result_status_traits<E>::is_constructible, int> = 0>
    explicit result_status(E &&e) noexcept(noexcept(std::declval<result_status>() = std::forward<E>(e)))
        : result_status()
    {
        *this = std::forward<E>(e);
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_TEMPLATEMETHODIMPLICITINSTANCIATION
    std::enable_if_t<deep::core::result_status_traits<E>::is_constructible, result_status &> operator=(E &&e) noexcept(noexcept(deep::core::result_category_for_enum<deep::core::remove_cvref_t<E>>::get(std::declval<E>()))) {
        this->set_data(deep::core::result_category_for_enum<deep::core::remove_cvref_t<E>>::get(std::forward<E>(e)), deep::core::result_severity::error, static_cast<int>(e));
        return *this;
    }

    bool operator==(const deep::core::result_status &b) const noexcept;
    bool operator!=(const deep::core::result_status &b) const noexcept;

private:
    void set_data(const deep::core::result_category &category, deep::core::result_severity severity, int value) noexcept;

    struct data;
    deep::core::pimpl::container<deep::core::result_status::data, sizeof(void *), alignof(void *), false> impl_;
};

template <typename E>
inline std::enable_if_t<deep::core::result_status_traits<E>::is_comparable, bool> operator==(const deep::core::result_status &rs, E &&e) noexcept
{
    return rs == deep::core::result_status{std::forward<E>(e)};
}

template <typename E>
inline std::enable_if_t<deep::core::result_status_traits<E>::is_comparable, bool> operator==(E &&e, const deep::core::result_status &rs) noexcept
{
    return deep::core::result_status{std::forward<E>(e)} == rs;
}

template <typename E>
inline std::enable_if_t<deep::core::result_status_traits<E>::is_comparable, bool> operator!=(const deep::core::result_status &rs, E &&e) noexcept
{
    return !(rs == e);
}

template <typename E>
inline std::enable_if_t<deep::core::result_status_traits<E>::is_comparable, bool> operator!=(E &&e, const deep::core::result_status &rs) noexcept
{
    return !(e == rs);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace std {

inline void swap(deep::core::result_status &a, deep::core::result_status &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_CORE_RESULTSTATUS_HPP_INCLUDED */
