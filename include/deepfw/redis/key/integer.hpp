#ifndef __DEEPFW_REDIS_KEY_INTEGER_HPP_INCLUDED
#define __DEEPFW_REDIS_KEY_INTEGER_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"

#include "deepfw/core/result_status.hpp"
#include "deepfw/core/pimpl.hpp"

#include <chrono>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {

class context;

namespace key {

class DEEPFW_REDISLIBRARY_PUBLIC integer
{
    DEEPFW_DECLARE_PIMPL(integer)
public:

    typedef long long type;

    integer(deepfw::redis::context &context, const std::string &key);
    integer(const deepfw::redis::key::integer &other);
    integer(deepfw::redis::key::integer &&other);
    ~integer();

    void set(const type &value, const std::chrono::milliseconds &timeout, deepfw::core::result_status &rs);
    void set(const type &value, deepfw::core::result_status &rs);
    type get(deepfw::core::result_status &rs) const;

    bool exists(deepfw::core::result_status &rs) const;
    void remove(deepfw::core::result_status &rs) const;

    type increment(type value, deepfw::core::result_status &rs);
    type increment(deepfw::core::result_status &rs);

private:
    friend deepfw::redis::context;

    integer();
};

} /* key */
} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_KEY_INTEGER_HPP_INCLUDED */
