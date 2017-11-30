#ifndef __DEEPFW_CORE_RESULT_STATUS_HPP_INCLUDED
#define __DEEPFW_CORE_RESULT_STATUS_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/result_category.hpp"

#include <string>
#include <unordered_map>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

template <typename T>
const deepfw::core::result_category &get_result_enum_category(const T &) = delete;

template <typename T>
struct is_result_status_enum
{
private:
    struct yes_t { char d_[1]; };
    struct no_t { char d_[2]; };

    template <typename U>
    static yes_t test(std::enable_if_t<
                          std::is_same<
                              decltype(get_result_enum_category(std::declval<U>())),
                              const deepfw::core::result_category &
                          >::value
                      > *) noexcept;

    template <typename U>
    static no_t test(...) noexcept;

public:
    static constexpr bool value = std::is_enum<T>::value && (sizeof(test<std::decay_t<T>>(nullptr)) == sizeof(yes_t));
};

class DEEPFW_CORELIBRARY_PUBLIC result_status final
{
public:
    result_status() noexcept;
    result_status(result_status &&other) noexcept;
    result_status(const result_status &other) = default;
    ~result_status() = default;

    void reset() noexcept;
    void swap(result_status &other) noexcept;

    bool has_failed() const noexcept;
    bool has_succedded() const noexcept;
    int get_value() const noexcept;
    const deepfw::core::result_category &get_category() const noexcept;
    std::string get_message() const;

    void set_severity(deepfw::core::result_severity s) noexcept;
    deepfw::core::result_severity get_severity() const noexcept;

    void set_argument(const std::string &name, const std::string &value);
    void set_arguments(const std::unordered_map<std::string, std::string> &args);
    std::unordered_map<std::string, std::string> get_arguments() const;
    std::string get_argument_value(const std::string &name) const;

    result_status &operator=(result_status &&other) noexcept;
    result_status &operator=(const result_status &other) = default;

    template <typename E>
    explicit result_status(E &&e, std::enable_if_t<deepfw::core::is_result_status_enum<E>::value> * = nullptr) noexcept(noexcept(std::declval<result_status>() = std::forward<E>(e)))
        : result_status()
    {
        *this = std::forward<E>(e);
    }

    template <typename E>
    std::enable_if_t<deepfw::core::is_result_status_enum<E>::value, result_status &> operator=(E &&e) noexcept(noexcept(deepfw::core::get_result_enum_category(e))) {
        this->set_data(deepfw::core::get_result_enum_category(e), deepfw::core::result_severity::error, static_cast<int>(e));
        return *this;
    }

private:
    void set_data(const deepfw::core::result_category &category, deepfw::core::result_severity severity, int value) noexcept;

    /*
    * Não está sendo utilizado PImpl aqui para que não haja alocação de memória ao
    * construir esta classe. Essa decisão foi tomada para evitar casos em que falte
    * memória para construir o objeto de erro que informa que não há memória.
    */
    int value_;
    deepfw::core::result_severity severity_;
    const deepfw::core::result_category *category_;
    std::unordered_map<std::string, std::string> arguments_;
};

DEEPFW_CORELIBRARY_PUBLIC bool operator==(const deepfw::core::result_status &a, const deepfw::core::result_status &b) noexcept;
DEEPFW_CORELIBRARY_PUBLIC bool operator!=(const deepfw::core::result_status &a, const deepfw::core::result_status &b) noexcept;

template <typename E>
inline std::enable_if_t<deepfw::core::is_result_status_enum<E>::value, bool> operator==(const deepfw::core::result_status &rs, E &&e) noexcept
{
    return rs == deepfw::core::result_status{std::forward<E>(e)};
}

template <typename E>
inline std::enable_if_t<deepfw::core::is_result_status_enum<E>::value, bool> operator==(E &&e, const deepfw::core::result_status &rs) noexcept
{
    return deepfw::core::result_status{std::forward<E>(e)} == rs;
}

template <typename E>
inline std::enable_if_t<deepfw::core::is_result_status_enum<E>::value, bool> operator!=(const deepfw::core::result_status &rs, E &&e) noexcept
{
    return !(rs == e);
}

template <typename E>
inline std::enable_if_t<deepfw::core::is_result_status_enum<E>::value, bool> operator!=(E &&e, const deepfw::core::result_status &rs) noexcept
{
    return !(e == rs);
}

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

namespace std {

inline void swap(deepfw::core::result_status &a, deepfw::core::result_status &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* __DEEPFW_CORE_RESULT_STATUS_HPP_INCLUDED */
