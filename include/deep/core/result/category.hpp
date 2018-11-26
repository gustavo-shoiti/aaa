#ifndef DEEP_CORE_RESULT_CATEGORY_HPP_INCLUDED
#define DEEP_CORE_RESULT_CATEGORY_HPP_INCLUDED

#include "deep/core/config.hpp"

#include <type_traits>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result {

enum class DEEPBASE_CORE_VISIBILITY_ENUM severity : int {
    success,
    warning,
    error
};

class status_item;

class DEEPBASE_CORE_VISIBILITY_CLASS category
{
public:
    typedef std::ptrdiff_t id_value;

    virtual ~category();

    virtual const char * get_name() const noexcept = 0;
    virtual const char * get_message(severity severity, int value) const noexcept = 0;
    virtual id_value get_id() const noexcept = 0;

protected:
    [[noreturn]] void item_not_found() const noexcept;
};

} /* result */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_RESULT_CATEGORY_HPP_INCLUDED */
