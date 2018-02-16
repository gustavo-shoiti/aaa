#ifndef __DEEPFW_CORE_RESULT_CATEGORY_HPP_INCLUDED
#define __DEEPFW_CORE_RESULT_CATEGORY_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

enum class result_severity {
    success,
    warning,
    error
};

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY result_category
{
public:
    result_category() noexcept;
    virtual ~result_category();

    virtual const char *get_name() const noexcept = 0;
    virtual std::string get_message(deepfw::core::result_severity severity, int value) const = 0;
};

DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY bool operator==(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept;
DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY bool operator!=(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept;
DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY bool operator<(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept;
DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY bool operator<=(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept;
DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY bool operator>(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept;
DEEPBASE_CORELIBRARY_FUNCTION_VISIBILITY bool operator>=(const deepfw::core::result_category &a, const deepfw::core::result_category &b) noexcept;

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_RESULT_CATEGORY_HPP_INCLUDED */
