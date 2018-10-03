#ifndef DEEP_JSON_NULL_HPP_INCLUDED
#define DEEP_JSON_NULL_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/core/pimpl.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_JSON_VISIBILITY_CLASS null
{
public:
    null() noexcept;
    null(null &&other) noexcept;
    null(const null &other) noexcept;
    ~null() noexcept;

    null& operator=(const null &other) noexcept;
    null& operator=(null &&other) noexcept;

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_NULL_HPP_INCLUDED */
