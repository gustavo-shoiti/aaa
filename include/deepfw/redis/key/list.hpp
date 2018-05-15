#ifndef __DEEPFW_REDIS_KEY_LIST_HPP_INCLUDED
#define __DEEPFW_REDIS_KEY_LIST_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"

#include "deepfw/core/result_status.hpp"
#include "deepfw/core/pimpl.hpp"

#include "deepfw/redis/result_status_code/reply.hpp"
#include "deepfw/redis/reply.hpp"
#include "deepfw/redis/command.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {

class context;

namespace key {

template <typename T> class list
{
    static_assert(!std::is_same<T, std::string>{} ||
                  !std::is_same<T, long long>{} ||
                  !std::is_same<T, deepfw::core::byte_array>{},
                  "Tipo não implementado para list");
public:

    list(deepfw::redis::context &context, const std::string &key)
        : context_{context},
          key_{key}
    {
    }

    void append(const T &value, deepfw::core::result_status &rs)
    {
        this->context_.execute({"RPUSH", {this->key_, value}}, rs);
    }

    T get_value(std::size_t index, deepfw::core::result_status &rs)
    {
        auto reply = this->context_.execute({"LINDEX", {this->key_, std::to_string(index)}}, rs);

        if(rs.has_failed())
            return {};

        auto reply_elements = reply.get_array_of_reply();

        if(reply_elements.size() != 1) {
            rs = deepfw::redis::result_status_code::reply::out_of_range;
            return {};
        }

        return get_value_from_reply(T{}, reply_elements[0], rs);
    }

    std::size_t size(deepfw::core::result_status &rs)
    {
        auto reply = this->context_.execute({"LLEN", {this->key_}}, rs);

        if(rs.has_failed())
            return {};

        return reply.get_integer(rs);
    }

    bool exists(deepfw::core::result_status &rs) const
    {
        auto reply = this->context_.execute({"EXISTS", {this->key_}}, rs);

        if(rs.has_failed())
            return {};

        auto returned = reply.get_integer(rs);

        if(rs.has_failed())
            return {};

        if(returned == 1)
            return true;

        return false;
    }

    void remove(deepfw::core::result_status &rs) const
    {
        auto reply = this->context_.execute({"DEL", {this->key_}}, rs);

        if(rs.has_failed())
            return;

        auto response = reply.get_integer(rs);

        if(rs.has_failed())
            return;

        if(response == 0)
            rs = deepfw::redis::result_status_code::reply::erro_ao_remover_valor;
    }

    void pop(deepfw::core::result_status &rs)
    {
        auto reply = this->context_.execute({"LPOP", {this->key_}}, rs);
    }

    ~list() {}

private:
    friend deepfw::redis::context;

    list();

    std::string get_value_from_reply(const std::string &, const deepfw::redis::reply &reply, deepfw::core::result_status &rs) {
        return reply.get_value(rs);
    }

    long long get_value_from_reply(long long, const deepfw::redis::reply &reply, deepfw::core::result_status &rs) {
        return reply.get_value_as_integer(rs);
    }

    deepfw::core::byte_array get_value_from_reply(const deepfw::core::byte_array &, const deepfw::redis::reply &reply, deepfw::core::result_status &rs) {
        return reply.get_value_as_byte_array(rs);
    }

    deepfw::redis::context &context_;
    const std::string key_;
};

} /* key */
} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_KEY_LIST_HPP_INCLUDED */
