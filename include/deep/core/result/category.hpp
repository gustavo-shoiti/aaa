#ifndef DEEP_CORE_RESULT_CATEGORY_HPP_INCLUDED
#define DEEP_CORE_RESULT_CATEGORY_HPP_INCLUDED

#include "deep/core/config.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result {

enum class DEEPBASE_CORE_VISIBILITY_ENUM severity : int {
    success,
    warning,
    error
};

class DEEPBASE_CORE_VISIBILITY_CLASS category
{
public:
    virtual ~category();

    virtual const char * get_name() const noexcept = 0;
    virtual const char * get_message(deep::core::result::severity severity, int value) const noexcept = 0;

    bool operator==(const category &other) const noexcept;
    bool operator!=(const category &other) const noexcept;

protected:
    [[noreturn]] void show_invalid_value_message_and_exit(int value) const;
};

} /* result */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_RESULT_CATEGORY_HPP_INCLUDED */
