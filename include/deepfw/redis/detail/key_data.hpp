#ifndef __DEEPFW_REDIS_DETAIL_KEY_DATA_HPP_INCLUDED
#define __DEEPFW_REDIS_DETAIL_KEY_DATA_HPP_INCLUDED

#include "deepfw/redis/context.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {
namespace detail {

struct DEEPFW_REDISLIBRARY_PRIVATE key_data
{
    deepfw::redis::context &context_;

    /* futuramente, se necessário, 'key_' pode ser do tipo deepfw::redis::argument (command.hpp) */
    std::string key_;
};

} /* detail */
} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_DETAIL_KEY_DATA_HPP_INCLUDED */
