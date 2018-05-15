#ifndef __DEEPFW_REDIS_DETAIL_REPLY_DATA_HPP_INCLUDED
#define __DEEPFW_REDIS_DETAIL_REPLY_DATA_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"

#include <hiredis/hiredis.h>

#include <vector>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {
namespace detail {

struct DEEPFW_REDISLIBRARY_PRIVATE reply_pointer
{
    reply_pointer() = delete;
    reply_pointer(redisReply *&&p);
    reply_pointer(const reply_pointer &other);

    reply_pointer(reply_pointer &&other);
    ~reply_pointer();

    redisReply * operator->() const;
    operator redisReply * ();
    bool operator==(redisReply * other) const;

    redisReply * ptr_;
};

struct DEEPFW_REDISLIBRARY_PRIVATE reply_data
{
    reply_data(redisReply *&&ptr);

    reply_data(const reply_data &other);
    reply_data(reply_data &&other);

    reply_pointer reply_;
    std::vector<reply_pointer> elements_;
};

} /* detail */
} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_DETAIL_REPLY_DATA_HPP_INCLUDED */
