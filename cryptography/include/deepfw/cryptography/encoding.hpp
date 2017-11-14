#ifndef __DEEPFW_CRYPTOGRAPHY_ENCODING_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_ENCODING_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {

enum class encoding
{
    der,
    pem
};

} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_ENCODING_HPP_INCLUDED */
