#ifndef DEEP_CRYPTOGRAPHY_ENCODING_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_ENCODING_HPP_INCLUDED

#include "deep/cryptography/config.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_ENUM encoding : int
{
    der,
    pem
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_ENCODING_HPP_INCLUDED */
