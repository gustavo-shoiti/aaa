#ifndef __DEEPFW_REDIS_CONTEXT_HPP_INCLUDED
#define __DEEPFW_REDIS_CONTEXT_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"
#include "deepfw/redis/tcp_connect.hpp"
#include "deepfw/redis/unix_connect.hpp"
#include "deepfw/redis/reply.hpp"

#include "deepfw/core/result_status.hpp"

#include "deepfw/redis/key/string.hpp"
#include "deepfw/redis/key/integer.hpp"
#include "deepfw/redis/key/bytes.hpp"
#include "deepfw/redis/key/list.hpp"
#include "deepfw/redis/command.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {

class DEEPFW_REDISLIBRARY_PUBLIC context
{
    DEEPFW_DECLARE_PIMPL(context)

public:
    context(const deepfw::redis::context &other) = delete;
    context(deepfw::redis::context &&other);
    ~context();

    static deepfw::redis::context connect(const deepfw::redis::tcp_connect &tcp_connect, deepfw::core::result_status &rs);
    static deepfw::redis::context connect(const deepfw::redis::unix_connect &unix_connect, deepfw::core::result_status &rs);
    static deepfw::redis::context connect(const deepfw::redis::tcp_connect &tcp_connect, const std::chrono::milliseconds &timeout, deepfw::core::result_status &rs);
    static deepfw::redis::context connect(const deepfw::redis::unix_connect &unix_connect, const std::chrono::milliseconds &timeout, deepfw::core::result_status &rs);

    deepfw::redis::key::string create_string(const std::string &key, deepfw::core::result_status &rs);
    deepfw::redis::key::integer create_integer(const std::string &key, deepfw::core::result_status &rs);
    deepfw::redis::key::bytes create_bytes(const std::string &key, deepfw::core::result_status &rs);

    template <typename T> deepfw::redis::key::list<T> create_list(const std::string &key, deepfw::core::result_status &) {
        return deepfw::redis::key::list<T>(*this, key);
    }

    deepfw::redis::reply execute(const deepfw::redis::command &cmd, deepfw::core::result_status &rs);

private:
    context();
};

} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */


#endif /* __DEEPFW_REDIS_CONTEXT_HPP_INCLUDED */
