#ifndef DEEP_CORE_STRINGCONVERTER_HPP_INCLUDED
#define DEEP_CORE_STRINGCONVERTER_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/math.hpp"
#include "deep/core/pimpl.hpp"
#include "deep/core/optional.hpp"
#include "deep/core/result/stack.hpp"
#include "deep/core/string_view.hpp"

#include <cstring>
#include <memory>

static int available_chars[] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, -1, -1,
                                -1, -1, -1, -1, -1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
                                35, -1, -1, -1, -1, -1, -1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32,
                                33, 34, 35, -1, -1, -1, -1, -1};

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class converter_result_category;

namespace converter_result_code {

using invalid_converter_parameter_t = deep::core::result::code<deep::core::converter_result_category, 1>;
using unsupported_argument_t = deep::core::result::code<deep::core::converter_result_category, 2>;

}

class DEEPBASE_CORE_VISIBILITY_CLASS converter_result_category : public deep::core::result::category
{
public:
    ~converter_result_category() override;

    const char * get_name() const noexcept override;
    const char * get_message(int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::core::converter_result_code::invalid_converter_parameter_t) const;
    void create(deep::core::result::stack::item &i, deep::core::converter_result_code::unsupported_argument_t) const;

    static const converter_result_category &instance() noexcept;
};

enum class DEEPBASE_CORE_VISIBILITY_ENUM converter_status : int
{
    success,
    insufficient_buffer,
    invalid_converter_parameter,
    unsupported_argument
};

namespace detail {

struct DEEPBASE_CORE_VISIBILITY_HIDDEN from_integer
{
    /* Default: base 10 */

    unsigned short base_ = 10;
    unsigned int minimum_ = 0;
    unsigned int maximum_ = 0;

    template <typename T>
    deep::core::converter_status make_chars(char *buffer, std::size_t &size, T value)
    {
        static_assert (std::is_integral<T>::value , "tipo invalido");

        if (this->maximum_ == 0)
            this->maximum_ = sizeof (T) * CHAR_BIT;


        if (this->base_ < 2 || this->base_ > 36) {
            return deep::core::converter_status::invalid_converter_parameter;
        }

        if (size < this->minimum_) {
            size = this->minimum_;
            return deep::core::converter_status::insufficient_buffer;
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
            return deep::core::converter_status::unsupported_argument;

        if (size_needed > size) {
            size = size_needed;
            return deep::core::converter_status::insufficient_buffer;
        }

        size = size_needed;
        std::memcpy(buffer, &tmp_string[reverse_index + 1], size_needed);

        return deep::core::converter_status::success;
    }
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN from_string
{
public:
    deep::core::converter_status make_chars(char *buffer, std::size_t &buffer_size, deep::core::string_view str)
    {
        return this->make_chars(buffer, buffer_size, str.data(), str.size());
    }

private:
    deep::core::converter_status make_chars(char *buffer, std::size_t &buffer_size, const char *str, std::size_t size)
    {
        if (size > buffer_size) {
            buffer_size = size;
            return deep::core::converter_status::insufficient_buffer;
        }

        buffer_size = size;
        std::memcpy(buffer, str, size);

        return deep::core::converter_status::success;
    }
};

template<typename T>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN to_integer
{
    /* Default: base 10 */
    short base_ = 10;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::converter_status make_value(T &value, const char *str, std::size_t size)
    {
        static_assert (std::is_integral<T>::value, "tipo invalido");

        if (this->base_ < 2 || this->base_ > 36) {
            return deep::core::converter_status::invalid_converter_parameter;
        }

        if (std::numeric_limits<T>::digits < size) {
            return deep::core::converter_status::unsupported_argument;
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
                return deep::core::converter_status::unsupported_argument;
            }

            value *= this->base_;
            value += a * sign;
        }

        return deep::core::converter_status::success;
    }
};

} /* detail */

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE chars_converter;

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<signed char> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<unsigned char> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<short> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<unsigned short> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<unsigned int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<long int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<unsigned long int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<long long int> : deep::core::detail::from_integer {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<unsigned long long int> : deep::core::detail::from_integer {};

//template <>
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<float> : deep::core::detail::from_float {};

//template <>
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<double> : deep::core::detail::from_float {};

//template <>
//struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<long double> : deep::core::detail::from_float {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<bool>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::converter_status make_chars(char *buffer, std::size_t &buffer_size, bool value)
    {
        if (value) {
            if (buffer_size < 4) {
                buffer_size = 4;
                return deep::core::converter_status::insufficient_buffer;
            }

            std::memcpy(buffer, "true", 4);
            buffer_size = 4;
        } else {
            if (buffer_size < 5) {
                buffer_size = 5;
                return deep::core::converter_status::insufficient_buffer;
            }

            std::memcpy(buffer, "false", 5);
            buffer_size = 5;
        }

        return deep::core::converter_status::success;
    }
};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<char>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::converter_status make_chars(char *buffer, std::size_t &buffer_size, char c)
    {
        if (buffer_size < 1) {
            buffer_size = 1;
            return deep::core::converter_status::insufficient_buffer;
        }

        buffer_size = 1;
        buffer[0] = c;
        return deep::core::converter_status::success;
    }

};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<char *> : deep::core::detail::from_string {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<const char *> : deep::core::detail::from_string {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<std::string> : deep::core::detail::from_string {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN chars_converter<deep::core::string_view> : deep::core::detail::from_string {};

template <typename T, typename Converter>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::converter_status to_chars(Converter &&conv, char *str, std::size_t &size, const T &value)
{
    return conv.make_chars(str, size, value);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::converter_status to_chars(char *str, std::size_t &size, const T &value)
{
    return deep::core::to_chars(chars_converter<T>{}, str, size, value);
}

/* ******************** ** ******************** ** ******************** ** ******************** */

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE value_converter;

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<signed char> : deep::core::detail::to_integer<signed char> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<unsigned char> : deep::core::detail::to_integer<unsigned char> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<short> : deep::core::detail::to_integer<short> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<unsigned short> : deep::core::detail::to_integer<unsigned short> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<int> : deep::core::detail::to_integer<int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<unsigned int> : deep::core::detail::to_integer<unsigned int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<long int> : deep::core::detail::to_integer<long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<unsigned long int> : deep::core::detail::to_integer<unsigned long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<long long int> : deep::core::detail::to_integer<long long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<unsigned long long int> : deep::core::detail::to_integer<unsigned long long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<bool>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::converter_status make_value(bool &value, const char *str, std::size_t size)
    {
        if (std::strncmp(str, "false", size) == 0 || std::strncmp(str, "FALSE", size) == 0)
            value = false;

        else if (std::strncmp(str, "true", size) == 0 || std::strncmp(str, "TRUE", size) == 0)
            value = true;
        else
            return deep::core::converter_status::unsupported_argument;

        return deep::core::converter_status::success;
    }
};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN value_converter<char>
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::converter_status make_value(char &value, const char *str, std::size_t size)
    {
        if (size > 1)
            return deep::core::converter_status::unsupported_argument;

        value = str[0];
        return deep::core::converter_status::success;
    }
};

template <typename Converter, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::converter_status from_chars(Converter &&conv, T &value, const char *str, std::size_t size)
{
    return conv.make_value(value, str, size);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline deep::core::converter_status from_chars(T &value, const char *str, std::size_t size)
{
    return deep::core::from_chars(value_converter<T>{}, value, str, size);
}

/* ******************** ** ******************** ** ******************** ** ******************** */

template <typename T, typename Converter>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline std::string to_string(Converter &&conv, const T &value, deep::core::result::stack &rs)
{
    char array[64];
    auto local_deleter = [&array](char *ptr) {
        if(ptr != array)
            delete [] ptr;
    };

    std::unique_ptr<char, decltype(local_deleter)> buffer(array, local_deleter);
    std::size_t bytes_needed = std::extent<decltype(array)>::value;
    deep::core::converter_status cs;

    do {
        cs = deep::core::to_chars(conv, buffer.get(), bytes_needed, value);

        switch(cs) {
        case deep::core::converter_status::insufficient_buffer:
            buffer.reset(new char[bytes_needed]);
            break;

        case deep::core::converter_status::invalid_converter_parameter:
            rs.push(deep::core::converter_result_code::invalid_converter_parameter_t());
            return "";

        case deep::core::converter_status::unsupported_argument:
            rs.push(deep::core::converter_result_code::unsupported_argument_t());
            return "";

        case deep::core::converter_status::success:
            break;
        }
    } while(cs != deep::core::converter_status::success);

    return std::string(buffer.get(), buffer.get() + bytes_needed);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline std::string to_string(const T &value, deep::core::result::stack &rs)
{
    return deep::core::to_string(deep::core::chars_converter<T>{}, value, rs);
}

/* ******************** ** ******************** ** ******************** ** ******************** */

template <typename T, typename Converter>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline T from_string(Converter &&conv, const std::string &str, deep::core::result::stack &rs)
{
    T value{};

    deep::core::converter_status cs = deep::core::from_chars(conv, value, str.data(), str.size());

    if (cs == deep::core::converter_status::invalid_converter_parameter)
        rs.assign(deep::core::converter_result_code::invalid_converter_parameter_t());
    else if (cs == deep::core::converter_status::unsupported_argument)
        rs.assign(deep::core::converter_result_code::unsupported_argument_t());

    return value;
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline T from_string(const std::string &str, deep::core::result::stack &rs)
{
    return deep::core::from_string<T>(value_converter<T>{}, str, rs);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_STRINGCONVERTER_HPP_INCLUDED */
