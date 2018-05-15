#ifndef __DEEPFW_REDIS_KEY_STRING_HPP_INCLUDED
#define __DEEPFW_REDIS_KEY_STRING_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"

#include "deepfw/core/result_status.hpp"
#include "deepfw/core/pimpl.hpp"

#include <chrono>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {

class context;

namespace key {

class DEEPFW_REDISLIBRARY_PUBLIC string
{
    DEEPFW_DECLARE_PIMPL(string)
public:
    typedef std::string type;

    string(deepfw::redis::context &context, const std::string &key);
    string(const deepfw::redis::key::string &other);
    string(deepfw::redis::key::string &&other);
    ~string();

    void set(const type &value, const std::chrono::milliseconds &timeout, deepfw::core::result_status &rs);
    void set(const type &value, deepfw::core::result_status &rs);
    type get(deepfw::core::result_status &rs) const;

    type::size_type length(deepfw::core::result_status &rs) const;
    bool exists(deepfw::core::result_status &rs) const;
    void remove(deepfw::core::result_status &rs) const;

private:
    friend deepfw::redis::context;

    string();
};

} /* key */
} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_KEY_STRING_HPP_INCLUDED */
