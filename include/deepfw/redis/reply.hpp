#ifndef __DEEPFW_REDIS_REPLY_HPP_INCLUDED
#define __DEEPFW_REDIS_REPLY_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"
#include "deepfw/redis/key/integer.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/result_status.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {

class DEEPFW_REDISLIBRARY_PUBLIC reply
{
    DEEPFW_DECLARE_PIMPL(reply)
public:
    reply(const reply &other);
    reply(reply &&other);
    ~reply();

    std::string get_value(deepfw::core::result_status &rs) const;
    deepfw::redis::key::integer::type get_integer(deepfw::core::result_status &rs) const;

    deepfw::redis::key::integer::type get_value_as_integer(deepfw::core::result_status &rs) const;
    deepfw::core::byte_array get_value_as_byte_array(deepfw::core::result_status &rs) const;

    std::vector<deepfw::redis::reply> get_array_of_reply() const;

private:
    friend deepfw::redis::context;

    reply();
};

} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_REPLY_HPP_INCLUDED */
