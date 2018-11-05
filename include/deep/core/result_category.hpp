#ifndef DEEP_CORE_RESULTCATEGORY_HPP_INCLUDED
#define DEEP_CORE_RESULTCATEGORY_HPP_INCLUDED

#include "deep/core/config.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_CORE_VISIBILITY_ENUM result_severity : int {
    success,
    warning,
    error
};

class DEEPBASE_CORE_VISIBILITY_CLASS result_category
{
public:
    result_category() noexcept;
    result_category(result_category &&) = delete;
    result_category(const result_category &) = delete;
    virtual ~result_category();

    virtual const char *get_name() const noexcept = 0;
    virtual std::string get_message(deep::core::result_severity severity, int value) const = 0;

    bool operator==(const deep::core::result_category &other) const noexcept;
    bool operator!=(const deep::core::result_category &other) const noexcept;
    bool operator<(const deep::core::result_category &other) const noexcept;
    bool operator<=(const deep::core::result_category &other) const noexcept;
    bool operator>(const deep::core::result_category &other) const noexcept;
    bool operator>=(const deep::core::result_category &other) const noexcept;
    result_category &operator=(result_category &&) = delete;
    result_category &operator=(const result_category &) = delete;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_RESULTCATEGORY_HPP_INCLUDED */
