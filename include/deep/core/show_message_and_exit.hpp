#ifndef DEEP_CORE_SHOWMESSAGEANDEXIT_HPP_INCLUED
#define DEEP_CORE_SHOWMESSAGEANDEXIT_HPP_INCLUED

#include "deep/core/config.hpp"

#include <cstdlib>
#include <cstdio>
#include <cstdarg>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <std::size_t N>
[[noreturn]] void show_message_and_exit(const char(&message)[N], int exit_code)
{
    std::fprintf(stderr, "%s", message);
    std::exit(exit_code);
}

template <std::size_t N>
[[noreturn]] void show_message_and_exit(int exit_code, const char(&format)[N], ...)
{
    std::va_list list;
    va_start(list, format);

    std::vfprintf(stderr, format, list);
    va_end(list);

    std::exit(exit_code);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_SHOWMESSAGEANDEXIT_HPP_INCLUED */
