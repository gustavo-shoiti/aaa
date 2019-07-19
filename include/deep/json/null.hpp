#ifndef DEEP_JSON_NULL_HPP_INCLUDED
#define DEEP_JSON_NULL_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl_ptr.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_JSON_VISIBILITY_CLASS null
{
public:
    null() noexcept;
    null(null &&other) noexcept;
    null(const null &other);
    ~null() noexcept;

    null& operator=(null &&other) noexcept;
    null& operator=(const null &other);

private:
    struct data;
    deep::core::pimpl_ptr<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_NULL_HPP_INCLUDED */
