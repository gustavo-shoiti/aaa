#ifndef DEEP_POSIX_GETUID_HPP_INCLUDED
#define DEEP_POSIX_GETUID_HPP_INCLUDED

#include "deep/posix/user.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

/*
 * De acordo com a documentação, as funções ::getuid e ::geteuid sempre são
 * executadas com sucesso.
*/
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::posix::user getuid();
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::posix::user geteuid();

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_GETUID_HPP_INCLUDED */
