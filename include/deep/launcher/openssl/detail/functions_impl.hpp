#ifndef DEEP_LAUNCHER_OPENSSL_DETAIL_FUNCTIONSIMPL_HPP_INCLUDED
#define DEEP_LAUNCHER_OPENSSL_DETAIL_FUNCTIONSIMPL_HPP_INCLUDED

#include "deep/launcher/openssl/config.hpp"
#include "deep/launcher/openssl/functions.hpp"

#include "deep/core/pimpl.hpp"

#include <unordered_map>
#include <string>

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace openssl {
namespace detail {

struct DEEPBASE_LAUNCHEROPENSSL_VISIBILITY_HIDDEN functions_data
{
    std::unordered_map<std::string, void *> map_;

    static void emplace(deep::launcher::openssl::functions &f, const char *function_name, void *function) {
        f.impl_->map_.emplace(function_name, function);
    }

    static void clear(deep::launcher::openssl::functions &f) {
        f.impl_->map_.clear();
    }
};

} /* detail */
} /* openssl */
DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /* DEEP_LAUNCHER_OPENSSL_DETAIL_FUNCTIONSIMPL_HPP_INCLUDED */
