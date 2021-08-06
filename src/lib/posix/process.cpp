#include "deep/posix/process.hpp"

#include <unistd.h>

deep::core::expected<::pid_t, deep::posix::error_code> deep::posix::fork()
{
	::pid_t pid = ::fork();

	if (pid < 0)
		return deep::core::make_unexpected(deep::posix::get_current_error_code());

	return pid;
}
