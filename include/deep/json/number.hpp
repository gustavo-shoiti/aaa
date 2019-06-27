#ifndef DEEP_JSON_NUMBER_HPP_INCLUDED
#define DEEP_JSON_NUMBER_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_JSON_VISIBILITY_CLASS number
{
    template <typename T, typename R> using enable_numeric_convertion = std::enable_if_t<std::is_integral<T>::value && !std::is_same<bool, deep::core::remove_cvref_t<T>>::value, R>;

public:
    number();
    number(number &&other);
    number(const number &other);
    ~number() noexcept;

    template <typename T, number::enable_numeric_convertion<T, int> = 0>
    number(T &&value) noexcept : number()
    {
        this->set_number(value);
    }

    bool is_int() const noexcept;
    int get_int() const;

    bool is_uint() const noexcept;
    unsigned int get_uint() const;

    bool is_lint() const noexcept;
    long int get_lint() const;

    bool is_ulint() const noexcept;
    unsigned long int get_ulint() const;

    bool is_llint() const noexcept;
    long long int get_llint() const;

    bool is_ullint() const noexcept;
    unsigned long long int get_ullint() const;

    number &operator=(const number &other) noexcept;
    number &operator=(number &&other) noexcept;

    template <typename T> number::enable_numeric_convertion<T, number>&
    operator=(T &&value) noexcept
    {
        this->set_number(value);
    }

private:    
    void set_number(int value) noexcept;
    void set_number(unsigned int value) noexcept;
    void set_number(long int value) noexcept;
    void set_number(unsigned long int value) noexcept;
    void set_number(long long int value) noexcept;
    void set_number(unsigned long long int value) noexcept;

    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_NUMBER_HPP_INCLUDED */
