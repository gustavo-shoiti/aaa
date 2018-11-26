#ifndef DEEP_CORE_RESULT_STATUSCODE_HPP_INCLUDED
#define DEEP_CORE_RESULT_STATUSCODE_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/result/category.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result {

template <typename T, int V>
class DEEPBASE_CORE_VISIBILITY_TEMPLATECLASSINSTANCIATION status_code
{
public:
    static constexpr int get_value() noexcept {
        return V;
    }
};

} /* result */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_RESULT_STATUSCODE_HPP_INCLUDED */
