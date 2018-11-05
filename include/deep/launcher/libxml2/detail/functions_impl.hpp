#ifndef DEEP_LAUNCHER_LIBXML2_DETAIL_FUNCTIONSIMPL_HPP_INCLUDED
#define DEEP_LAUNCHER_LIBXML2_DETAIL_FUNCTIONSIMPL_HPP_INCLUDED

#include "deep/launcher/libxml2/config.hpp"
#include "deep/launcher/libxml2/functions.hpp"

#include "deep/core/pimpl.hpp"

#include <unordered_map>
#include <string>

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace libxml2 {
namespace detail {

struct DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_HIDDEN functions_data
{
    ::xmlFreeFunc *free_func_ptr_ = nullptr;
    std::unordered_map<std::string, void *> map_;

    static void emplace(deep::launcher::libxml2::functions &f, const char * name_of_function, void * function) {
        f.impl_->map_.emplace(name_of_function, function);
    }

    static void set_free_func(deep::launcher::libxml2::functions &f, ::xmlFreeFunc *free_func) {
        f.impl_->free_func_ptr_ = free_func;
    }

    static void clear(deep::launcher::libxml2::functions &f) {
        f.impl_->map_.clear();
    }
};

} /* detail */
} /* libxml2 */
DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /*  DEEP_LAUNCHER_LIBXML2_DETAIL_FUNCTIONS_IMPL_HPP_INCLUDED */
