#ifndef DEEP_LOG_CATEGORY_HPP_INCLUDED
#define DEEP_LOG_CATEGORY_HPP_INCLUDED

#include "config.h"

#include "deep/core/string_converter.hpp"

#include <string>

namespace deep {
namespace log {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_LOG_VISIBILITY_ENUM level : int
{
    critical,
    error,
    warning,
    information,
    debug
};

class DEEPBASE_LOG_VISIBILITY_CLASS rules
{
public:
    rules() noexcept;
    rules(const rules &) noexcept;
    rules(rules &&) noexcept;
    ~rules() noexcept;

    rules &operator=(const rules &) noexcept;
    rules &operator=(rules &&) noexcept;

    void set_level(deep::log::level level);
    deep::log::level get_level() const;

    bool level_enabled(deep::log::level level) const;

private:
    deep::log::level level_;
};

class DEEPBASE_LOG_VISIBILITY_CLASS category
{
public:
    category();
    category(const std::string &str);
    category(const category &other);
    category(category &&other) noexcept;
    ~category() noexcept;

    category &operator=(const category &);
    category &operator=(category &&);

    const char *name() const;

    bool is_critical_enabled() const;
    bool is_error_enabled() const;
    bool is_warning_enabled() const;
    bool is_information_enabled() const;
    bool is_debug_enabled() const;

private:
    std::string name_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* log */

namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct DEEPBASE_LOG_VISIBILITY_CLASS chars_converter<deep::log::level>
{
    deep::core::converter_status make_chars(char *buffer, std::size_t &buffer_size, deep::log::level l);
};

template <> struct DEEPBASE_LOG_VISIBILITY_CLASS value_converter<deep::log::level>
{
    deep::core::converter_status make_value(deep::log::level &l, const char *str, std::size_t size);
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif  /*DEEP_LOG_CATEGORY_HPP_INCLUDED*/
