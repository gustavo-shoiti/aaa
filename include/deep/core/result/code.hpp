#ifndef DEEP_CORE_RESULT_CODE_HPP_INCLUDED
#define DEEP_CORE_RESULT_CODE_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/result/category.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result {

template <typename Category, int Value>
class DEEPBASE_CORE_VISIBILITY_TEMPLATECLASS code
{
public:
    static const Category &get_category() noexcept(noexcept(Category::instance())) {
        return Category::instance();
    }

    static constexpr int get_value() noexcept {
        return Value;
    }
};

} /* result */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_RESULT_CODE_HPP_INCLUDED */
