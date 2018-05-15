#ifndef __DEEPFW_REDIS_KEY_BYTES_HPP_INCLUDED
#define __DEEPFW_REDIS_KEY_BYTES_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"

#include "deepfw/core/result_status.hpp"
#include "deepfw/core/pimpl.hpp"
#include "deepfw/core/byte_array.hpp"

#include <chrono>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {

class context;

namespace key {

class DEEPFW_REDISLIBRARY_PUBLIC bytes
{
    DEEPFW_DECLARE_PIMPL(bytes)
public:

    typedef deepfw::core::byte_array type;

    bytes(deepfw::redis::context &context, const std::string &key);
    bytes(const deepfw::redis::key::bytes &other);
    bytes(deepfw::redis::key::bytes &&other);
    ~bytes();

    void set(const type &value, const std::chrono::milliseconds &timeout, deepfw::core::result_status &rs);
    void set(const type &value, deepfw::core::result_status &rs);
    type get(deepfw::core::result_status &rs) const;

    type::size_type size(deepfw::core::result_status &rs) const;
    bool exists(deepfw::core::result_status &rs) const;
    void remove(deepfw::core::result_status &rs) const;

private:
    friend deepfw::redis::context;

    bytes();
};

} /* key */
} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_KEY_BYTES_HPP_INCLUDED */
