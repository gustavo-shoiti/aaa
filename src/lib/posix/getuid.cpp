#include "deep/posix/getuid.hpp"

#include "deep/posix/user_p.hpp"

#include <unistd.h>

deep::posix::user deep::posix::getuid()
{
    deep::posix::user user;
    auto &user_d = deep::core::pimpl::get(&user);
    user_d = ::getuid();

    return user;
}

deep::posix::user deep::posix::geteuid()
{
    deep::posix::user user;
    auto &user_d = deep::core::pimpl::get(&user);
    user_d = ::geteuid();

    return user;
}
