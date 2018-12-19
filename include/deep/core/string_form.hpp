#ifndef DEEP_CORE_STRINGFORM_HPP_INCLUDED
#define DEEP_CORE_STRINGFORM_HPP_INCLUDED

#include "config.hpp"

#include "math.hpp"
#include "pimpl.hpp"
#include "optional.hpp"
#include "result/stack.hpp"

#include <cstring>

static int available_chars[] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, -1, -1,
                                -1, -1, -1, -1, -1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
                                35, -1, -1, -1, -1, -1, -1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32,
                                33, 34, 35, -1, -1, -1, -1, -1};

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_CORE_VISIBILITY_ENUM formatter_status : int
{
    success,
    insufficient_buffer,
    invalid_formatter_parameter,
    unsupported_argument
};

namespace detail {

struct DEEPBASE_CORE_VISIBILITY_CLASS from_integer
{
    /* Default: base 10 */
    unsigned short base_ = 10;
    unsigned int minimum_ = 0;
    unsigned int maximum_ = 0;

    template <typename T>
    deep::core::formatter_status make_chars(char *buffer, std::size_t &size, T value)
    {
        static_assert (std::is_integral<T>::value , "tipo invalido");

        if (this->maximum_ == 0)
            this->maximum_ = sizeof (T) * CHAR_BIT;


        if (this->base_ < 2 || this->base_ > 36) {
            return deep::core::formatter_status::invalid_formatter_parameter;
        }

        if (size < this->minimum_) {
            size = this->minimum_;
            return deep::core::formatter_status::insufficient_buffer;
        }

        const char values[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        T tmp_value = value;

        char tmp_string[(sizeof (T) * CHAR_BIT) + 1]{};
        std::size_t tmp_string_size = sizeof (T) * CHAR_BIT;
        std::size_t reverse_index = tmp_string_size;

        do {
            T mod = deep::core::absolute_number(tmp_value % this->base_);

            tmp_string[reverse_index] = values[mod];
            reverse_index--;

            tmp_value /= this->base_;
        } while (tmp_value != 0 || (tmp_string_size - reverse_index) < this->minimum_);

        if (value < 0)
            tmp_string[reverse_index--] = '-';

        std::size_t size_needed = tmp_string_size - reverse_index;

        if (size_needed > this->maximum_)
            return deep::core::formatter_status::unsupported_argument;

        if (size_needed > size) {
            size = size_needed;
            return deep::core::formatter_status::insufficient_buffer;
        }

        size = size_needed;
        std::memcpy(buffer, &tmp_string[reverse_index + 1], size_needed);

        return deep::core::formatter_status::success;
    }
};

struct DEEPBASE_CORE_VISIBILITY_CLASS from_string
{
    deep::core::formatter_status make_chars(char *buffer, std::size_t &buffer_size, const char *str)
    {
        return this->make_chars(buffer, buffer_size, str, std::strlen(str));
    }

    deep::core::formatter_status make_chars(char *buffer, std::size_t &buffer_size, const std::string &str)
    {
        return this->make_chars(buffer, buffer_size, str.data(), str.size());
    }

private:
    deep::core::formatter_status make_chars(char *buffer, std::size_t &buffer_size, const char *str, std::size_t size)
    {
        if (size > buffer_size) {
            buffer_size = size;
            return deep::core::formatter_status::insufficient_buffer;
        }

        buffer_size = size;
        std::memcpy(buffer, str, size);

        return deep::core::formatter_status::success;
    }
};

template<typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE to_integer
{
    /* Default: base 10 */
    short base_ = 10;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::formatter_status make_value(const char *str, std::size_t size, T &value)
    {
        static_assert (std::is_integral<T>::value, "tipo invalido");

        if (this->base_ < 2 || this->base_ > 36) {
            return deep::core::formatter_status::invalid_formatter_parameter;
        }

        if (std::numeric_limits<T>::digits < size) {
            return deep::core::formatter_status::unsupported_argument;
        }

        value = 0;
        std::size_t index = 0;
        int sign = 1;

        if (str[index] == '-') {
            index++;
            sign = -1;
        }

        for (; index < size; index++) {
            int a = available_chars[static_cast<int>(str[index])];

            if (a == -1 || a >= this->base_) {
                return deep::core::formatter_status::unsupported_argument;
            }

            value *= this->base_;
            value += a * sign;
        }

        return deep::core::formatter_status::success;
    }
};

} /* detail */

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE chars_formatter;

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<signed char> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<unsigned char> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<short> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<unsigned short> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<unsigned int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<long int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<unsigned long int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<long long int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<unsigned long long int> : deep::core::detail::from_integer {};

//template <>
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<float> : deep::core::detail::from_float {};

//template <>
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<double> : deep::core::detail::from_float {};

//template <>
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<long double> : deep::core::detail::from_float {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<char>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::formatter_status make_chars(char *buffer, std::size_t buffer_size, char c)
    {
        if (buffer_size < 1) {
            buffer_size = 1;
            return deep::core::formatter_status::insufficient_buffer;
        }

        buffer_size = 1;
        buffer[0] = c;
        return deep::core::formatter_status::success;
    }

};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<char *> : deep::core::detail::from_string {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<const char *> : deep::core::detail::from_string {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_formatter<std::string> : deep::core::detail::from_string {};

template <typename T, typename Formatter>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status to_chars(Formatter &&form, char *str, std::size_t &size, const T &value)
{
    return form.make_chars(str, size, value);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status to_chars(char *str, std::size_t &size, const T &value)
{
    return deep::core::to_chars(chars_formatter<T>{}, str, size, value);
}

/* ******************** ** ******************** ** ******************** ** ******************** */

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE value_formatter;

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_formatter<short> : deep::core::detail::to_integer<short> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_formatter<unsigned short> : deep::core::detail::to_integer<unsigned short> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_formatter<int> : deep::core::detail::to_integer<int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_formatter<unsigned int> : deep::core::detail::to_integer<unsigned int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_formatter<long int> : deep::core::detail::to_integer<long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_formatter<unsigned long int> : deep::core::detail::to_integer<unsigned long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_formatter<long long int> : deep::core::detail::to_integer<long long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_formatter<unsigned long long int> : deep::core::detail::to_integer<unsigned long long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_formatter<char>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::formatter_status make_value(const char *str, std::size_t size, char &value)
    {
        if (size > 1) {
            return deep::core::formatter_status::unsupported_argument;
        }

        value = str[0];
        return deep::core::formatter_status::success;
    }

};

template <typename Formatter, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status from_chars(Formatter &&form, const char *str, std::size_t size, T &value)
{
    return form.make_value(str, size, value);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status from_chars(const char *str, std::size_t size, T &value)
{
    return deep::core::from_chars(value_formatter<T>{}, str, size, value);
}

/* ******************** ** ******************** ** ******************** ** ******************** */

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE string_buffer;

template <>
struct DEEPBASE_CORE_VISIBILITY_CLASS string_buffer<std::string>
{
public:
    string_buffer();
    string_buffer(std::string *str);
    ~string_buffer();

    char *prepare(std::size_t size);
    char *commit(std::size_t size);

    std::string get_string() const;

    char *data();
    std::size_t size();

private:
    struct dados;
    deep::core::pimpl::container<dados> impl_;
};

template <typename Formatter, typename String, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status to_string(Formatter &&form, String &str, const T &value)
{
    string_buffer<String> buffer;
    std::size_t bytes_needed = 0;
    deep::core::formatter_status fs;

    do {
        buffer.prepare(bytes_needed);
        fs = to_chars(form, buffer.data(), bytes_needed, value);
    } while(fs == deep::core::formatter_status::insufficient_buffer);

    if (fs != deep::core::formatter_status::success)
        return fs;

    buffer.commit(bytes_needed);

    str = buffer.get_string();
    return deep::core::formatter_status::success;
}

template <typename String, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status to_string(String &str, const T &value)
{
    return deep::core::to_string(chars_formatter<T>{}, str, value);
}

template <typename Formatter, typename String, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status to_string(Formatter &&form, deep::core::optional<String> &str, const T &value)
{
    String string;
    deep::core::formatter_status fs = to_string(form, string, value);
    if (fs == deep::core::formatter_status::success)
        str = string;

    return fs;
}

template  <typename String, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status to_string(deep::core::optional<String> &str, const T &value)
{
    return deep::core::to_string(chars_formatter<T>{}, str, value);
}

/* ******************** ** ******************** ** ******************** ** ******************** */

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE const_string_buffer;

template <>
struct DEEPBASE_CORE_VISIBILITY_CLASS const_string_buffer<std::string>
{
public:
    const_string_buffer(const std::string *str);
    ~const_string_buffer();

    const char *data() const;
    std::size_t size() const;

private:
    struct dados;
    deep::core::pimpl::container<dados> impl_;
};

template <typename Formatter, typename String, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status from_string(Formatter &&form, const String &str, T &value)
{
    const_string_buffer<String> buffer(&str);
    return from_chars(form, buffer.data(), buffer.size(), value);
}

template <typename String, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status from_string(const String &str, T &value)
{
    return from_string(value_formatter<T>{}, str, value);
}

template  <typename Formatter, typename String, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status from_string(Formatter &&form, const String &str, deep::core::optional<T> &value)
{
    T val;
    const_string_buffer<String> buffer(&str);

    deep::core::formatter_status fs = deep::core::from_chars(form, buffer.data(), buffer.size(), val);
    if (fs == deep::core::formatter_status::success)
        value = val;

    return fs;
}

template <typename String, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::formatter_status from_string(const String &str, deep::core::optional<T> &value)
{
    return from_string(value_formatter<T>{}, str, value);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_STRINGFORM_HPP_INCLUDED */
