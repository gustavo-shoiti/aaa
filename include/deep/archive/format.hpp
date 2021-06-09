#ifndef DEEP_ARCHIVE_FORMAT_HPP_INCLUDED
#define DEEP_ARCHIVE_FORMAT_HPP_INCLUDED

#include "deep/archive/config.h"

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_ARCHIVE_VISIBILITY_ENUM format : int {
    cpio,
    gnutar,
    seven_zip,
    zip,
    raw
};

DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

#endif /* DEEP_ARCHIVE_FORMAT_HPP_INCLUDED */
