#ifndef DEEP_POSIX_PROCESS_HPP_INCLUDED
#define DEEP_POSIX_PROCESS_HPP_INCLUDED

#include "deep/core/expected.hpp"
#include "deep/posix/error_code.hpp"

#include <sys/types.h>

namespace deep {
namespace posix {

deep::core::expected<::pid_t, deep::posix::error_code> fork();

} /* posix */
} /* deep */

#endif /* DEEP_POSIX_PROCESS_HPP_INCLUDED */
