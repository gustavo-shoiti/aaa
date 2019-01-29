#ifndef DEEP_LAUNCHER_CURL_LIBRARYSPECIFICATION_HPP_INCLUDED
#define DEEP_LAUNCHER_CURL_LIBRARYSPECIFICATION_HPP_INCLUDED

#include "deep/launcher/curl/config.hpp"
#include "deep/launcher/curl/functions.hpp"

#include "deep/core/pimpl.hpp"

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace curl {

class DEEPBASE_LAUNCHERCURL_VISIBILITY_CLASS library_specification
{
public:
    library_specification(const library_specification &) = delete;
    ~library_specification();

    static library_specification &create_static_instance();

    const deep::launcher::curl::functions *get_functions() const noexcept;

    library_specification &operator=(const library_specification &) = delete;

private:
    library_specification();

    /* Esse métodos estão declarados aqui mas não são implementados de propósito */
    library_specification(library_specification &&) noexcept;
    library_specification &operator=(library_specification &&) noexcept;
    /* */

    class data;
    deep::core::pimpl::container<data> impl_;
};

} /* curl */
DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /* DEEP_LAUNCHER_CURL_LIBRARYSPECIFICATION_HPP_INCLUDED */
