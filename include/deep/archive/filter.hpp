#ifndef DEEP_ARCHIVE_FILTER_HPP_INCLUDED
#define DEEP_ARCHIVE_FILTER_HPP_INCLUDED

#include "deep/archive/config.hpp"

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_ARCHIVE_VISIBILITY_ENUM filter : int {
    bzip2,
    compress,
    gzip,
    lzma,
    xz
};

DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

#endif /* DEEP_ARCHIVE_FILTER_HPP_INCLUDED */
