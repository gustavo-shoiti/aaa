#ifndef DEEP_CORE_TEXTFORMATTER_HPP_INCLUDED
#define DEEP_CORE_TEXTFORMATTER_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/pimpl.hpp"
#include "deep/core/string_converter.hpp"
#include "deep/core/string_view.hpp"

#include <vector>
#include <memory>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE default_converter
{
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline bool set_params(deep::core::string_view)
    {
        return true;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline deep::core::chars_converter<T> get_converter() const
    {
        return this->converter_;
    }

private:
    deep::core::chars_converter<T> converter_;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE integer_converter
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline bool set_params(deep::core::string_view params)
    {
        static_assert(std::is_integral<T>::value, "tipo inválido");

        /* {0: 10| 14| 14} */
            /* 10| 14| 14 */

        if(!this->parse_numeric_parameter(this->converter_.base_, params))
            return false;

        if(!params.empty() && !this->parse_numeric_parameter(this->converter_.minimum_, params))
            return false;

        if(!params.empty() && !this->parse_numeric_parameter(this->converter_.maximum_, params))
            return false;

        return true;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline deep::core::chars_converter<T> get_converter() const
    {
        return this->converter_;
    }

private:
    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE bool parse_numeric_parameter(U &target, deep::core::string_view &params) {
        std::size_t non_whitespace_pos = deep::core::string_view::npos;
        std::size_t non_whitespace_size = 0;
        std::size_t param_size = 0;

        for(std::size_t n = 0; n < params.size(); ++n) {
            if(params[n] == '|')
                break;

            if(params[n] != ' ')  {
                if(non_whitespace_pos == deep::core::string_view::npos)
                    non_whitespace_pos = n;

                non_whitespace_size = (n - non_whitespace_pos) + 1;
            }

            param_size++;
        }

        bool parameter_has_valid_value;

        if(non_whitespace_pos != deep::core::string_view::npos) {
            parameter_has_valid_value = deep::core::from_chars(target, params.data() + non_whitespace_pos, non_whitespace_size) == deep::core::converter_status::success;
        } else {
            parameter_has_valid_value = true;
        }

        params.remove_prefix(std::min(param_size + 1, params.size()));

        return parameter_has_valid_value;
    }

    deep::core::chars_converter<T> converter_;
};

} /* detail */

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE arg_converter : deep::core::detail::default_converter<T> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<signed char> : deep::core::detail::integer_converter<signed char> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<unsigned char> : deep::core::detail::integer_converter<unsigned char> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<short> : deep::core::detail::integer_converter<short> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<unsigned short> : deep::core::detail::integer_converter<unsigned short> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<int> : deep::core::detail::integer_converter<int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<unsigned int> : deep::core::detail::integer_converter<unsigned int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<long int> : deep::core::detail::integer_converter<long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<unsigned long int> : deep::core::detail::integer_converter<unsigned long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<long long int> : deep::core::detail::integer_converter<long long int> {};

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN arg_converter<unsigned long long int> : deep::core::detail::integer_converter<unsigned long long int> {};

/* argument*/
struct DEEPBASE_CORE_VISIBILITY_CLASS argument
{
public:
    struct pimpl_allocator_type;

    argument();
    argument(const argument &other);
    ~argument();

    void set_name(const std::string &value);
    std::string get_name() const;   

    void set_begin(const std::size_t &index);
    std::size_t get_begin() const;

    void set_end(const std::size_t &index);
    std::size_t get_end() const;

    void set_params(const std::string &params);
    std::string get_params() const;

    void set_full_arg(const std::string &arg);
    std::string get_full_arg() const;

    argument &operator=(const argument &other);

    void swap(argument &other) noexcept;

private:
    deep::core::pimpl::storage<argument> impl_;
};

/* text formatter*/
class DEEPBASE_CORE_VISIBILITY_CLASS text_formatter
{
    text_formatter &replace_arg_escape_impl(const std::string &arg, const std::string &value);

public:
    struct pimpl_allocator_type;

    text_formatter();
    text_formatter(const text_formatter &other);
    text_formatter(text_formatter &&other) noexcept;
    ~text_formatter();
    text_formatter &operator=(const text_formatter &other);
    text_formatter &operator=(text_formatter &&other) noexcept;

    static text_formatter parser(deep::core::string_view str);

    bool has_arg_escape(std::size_t arg_index);
    bool has_arg_args(std::size_t arg_index);

    std::vector<deep::core::argument> get_arguments();

    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE text_formatter &replace_arg_escape(std::size_t arg_index, T &&value)
    {
        char str_index[4]{};
        std::size_t size = sizeof (str_index) / sizeof (*str_index);

        if(deep::core::to_chars(str_index, size, arg_index) != deep::core::converter_status::success)
            return *this;

        for(auto arg : this->get_arguments()) {
            if (arg.get_name() == str_index) {
                deep::core::arg_converter<std::decay_t<T>> conv;

                if (!arg.get_params().empty()) {
                    if (!conv.set_params(arg.get_params())) {
                        this->replace_arg_escape_impl(arg.get_full_arg(), "<" + arg.get_name() + ": Parameter parser error>");
                        continue;
                    }
                }

                std::size_t required_size = 32;
                std::unique_ptr<char[]> buffer(new char[required_size]);

                do {
                    switch(deep::core::to_chars(conv.get_converter(), buffer.get(), required_size, value)) {
                    case deep::core::converter_status::insufficient_buffer:
                        buffer.reset(new char[required_size]);
                        continue;

                    case deep::core::converter_status::success:
                        this->replace_arg_escape_impl(arg.get_full_arg(), std::string(buffer.get(), buffer.get() + required_size));
                        break;

                    case deep::core::converter_status::unsupported_argument:
                        this->replace_arg_escape_impl(arg.get_full_arg(), "<" + arg.get_name()+ ": Invalid value>");
                        break;

                    case deep::core::converter_status::invalid_converter_parameter:
                        this->replace_arg_escape_impl(arg.get_full_arg(), "<" + arg.get_name() + ": Invalid param>");
                        break;
                    }

                    break;
                } while(true);
            }
        }

        return *this;
    }

    std::string make_string();


    void swap(text_formatter &other) noexcept;

private:
    deep::core::pimpl::storage<text_formatter> impl_;
};

template <std::size_t N, typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline void format_arg(text_formatter &fmt, T &&arg)
{
    if (fmt.has_arg_escape(N)) {
        fmt.replace_arg_escape(N, std::forward<T>(arg));
    }
}

template <typename ...Args, std::size_t... I>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline void format_impl(text_formatter &fmt, std::index_sequence<I...>, Args &&...args)
{
    int dummy[] = {
        (format_arg<I>(fmt, std::forward<Args>(args)), 0)..., 0
    };

    (void) dummy;
}

template <typename ...Args>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline std::string format(deep::core::string_view message, Args &&...args)
{
    auto fmt = deep::core::text_formatter::parser(message);

    format_impl(fmt, std::make_index_sequence<sizeof... (Args)>{}, std::forward<Args>(args)...);

    return fmt.make_string();
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_TEXTFORMATTER_HPP_INCLUDED */
