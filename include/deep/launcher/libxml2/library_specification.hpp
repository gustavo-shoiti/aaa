#ifndef DEEP_LAUNCHER_LIBXML2_LIBRARYSPECIFICATION_HPP_INCLUDED
#define DEEP_LAUNCHER_LIBXML2_LIBRARYSPECIFICATION_HPP_INCLUDED

#include "deep/launcher/libxml2/config.hpp"
#include "deep/launcher/libxml2/functions.hpp"

#include "deep/core/pimpl.hpp"

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace libxml2 {

class DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_CLASS library_specification
{
public:
    library_specification(const library_specification &) = delete;
    ~library_specification();

    static library_specification &create_static_instance();

    const deep::launcher::libxml2::functions *get_functions() const noexcept;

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

} /* libxml2 */
DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /*  DEEP_LAUNCHER_LIBXML2_LIBRARYSPECIFICATION_HPP_INCLUDED */
