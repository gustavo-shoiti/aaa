#ifndef DEEP_CORE_RESULT_ARGUMENT_HPP_INCLUDED
#define DEEP_CORE_RESULT_ARGUMENT_HPP_INCLUDED

#include "deep/core/result/range.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result {
namespace detail {

struct argument_data;

} /* detail */

class DEEPBASE_CORE_VISIBILITY_CLASS argument
{
public:
    argument(argument &&other) noexcept;
    argument(const argument &other) noexcept;
    argument &operator=(argument &&other) noexcept;
    argument &operator=(const argument &other) noexcept;
    argument(const char * name, const char * value) noexcept;
    ~argument();

    const char * get_name() const noexcept;
    const char * get_value() const noexcept;

private:
    deep::core::result::detail::argument_data * impl_;
};

} /* result */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_RESULT_ARGUMENT_HPP_INCLUDED */
