#ifndef __DEEPFW_REDIS_UNIX_CONNECT_HPP_INCLUDED
#define __DEEPFW_REDIS_UNIX_CONNECT_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {

class DEEPFW_REDISLIBRARY_PUBLIC unix_connect
{
    DEEPFW_DECLARE_PIMPL(unix_connect)

public:
    unix_connect() = delete;
    unix_connect(const std::string &path);
    ~unix_connect();

    std::string get_path() const;
};

} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_UNIX_CONNECT_HPP_INCLUDED */
