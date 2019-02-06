#ifndef DEEP_LAUNCHER_CURL_DETAIL_FUNCTIONSIMPL_HPP_INCLUDED
#define DEEP_LAUNCHER_CURL_DETAIL_FUNCTIONSIMPL_HPP_INCLUDED

#include "deep/launcher/curl/config.hpp"
#include "deep/launcher/curl/functions.hpp"

#include "deep/core/pimpl.hpp"

#include <unordered_map>
#include <string>

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace curl {
namespace detail {

struct DEEPBASE_LAUNCHERCURL_VISIBILITY_HIDDEN functions_data
{
    std::unordered_map<std::string, void *> map_;

    static void emplace(deep::launcher::curl::functions &f, const char *function_name, void *function) {
        f.impl_->map_.emplace(function_name, function);
    }

    static void clear(deep::launcher::curl::functions &f) {
        f.impl_->map_.clear();
    }
};

} /* detail */
} /* curl */
DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /* DEEP_LAUNCHER_CURL_DETAIL_FUNCTIONSIMPL_HPP_INCLUDED */
