#include "deepfw/redis/key/integer.hpp"
#include "deepfw/redis/command.hpp"

#include "deepfw/redis/detail/key_data.hpp"

#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/utility.hpp"

DEEPFW_DEFINE_PIMPL(deepfw::redis::key::integer, deepfw::redis::detail::key_data)

deepfw::redis::key::integer::integer(deepfw::redis::context &context, const std::string &key)
{
    deepfw::core::pimpl::construct_data(this, context, key);
}

deepfw::redis::key::integer::integer(const deepfw::redis::key::integer &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deepfw::redis::key::integer::integer(deepfw::redis::key::integer &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deepfw::redis::key::integer::~integer()
{
    deepfw::core::pimpl::destruct_data(this);
}

deepfw::redis::key::integer::integer()
{
}

void deepfw::redis::key::integer::set(const deepfw::redis::key::integer::type &value, const std::chrono::milliseconds &timeout, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);

    deepfw::redis::command cmd{"SET", {d.key_, value}};

    if(timeout != std::chrono::milliseconds::zero()) {
        cmd.append_argument(std::string("PX"));
        cmd.append_argument(deepfw::core::integral_to_string(deepfw::core::adjust_integral<std::uint64_t>(timeout.count())));
    }

    auto reply = d.context_.execute(cmd, rs);

    if(rs.has_failed())
        return;

    std::string status = reply.get_value(rs);

    if(rs.has_failed())
        return;

    if(status != "OK")
        rs = deepfw::redis::result_status_code::reply::erro_ao_inserir_valor;
}

void deepfw::redis::key::integer::set(const deepfw::redis::key::integer::type &value, deepfw::core::result_status &rs)
{
    return this->set(value, std::chrono::milliseconds::zero(), rs);
}

deepfw::redis::key::integer::type deepfw::redis::key::integer::get(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);
    auto reply = d.context_.execute({"GET", {d.key_}}, rs);

    if(rs.has_failed())
        return {};

    return reply.get_value_as_integer(rs);
}

bool deepfw::redis::key::integer::exists(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);

    auto reply = d.context_.execute({"EXISTS", {d.key_}}, rs);

    if(rs.has_failed())
        return {};

    auto returned = reply.get_integer(rs);

    if(rs.has_failed())
        return {};

    if(returned == 1)
        return true;

    return false;
}

void deepfw::redis::key::integer::remove(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);

    auto reply = d.context_.execute({"DEL", {d.key_}}, rs);

    if(rs.has_failed())
        return;

    auto response = reply.get_integer(rs);

    if(rs.has_failed())
        return;

    if(response == 0)
        rs = deepfw::redis::result_status_code::reply::erro_ao_remover_valor;
}

deepfw::redis::key::integer::type deepfw::redis::key::integer::increment(deepfw::redis::key::integer::type value, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);

    auto reply = d.context_.execute({"INCRBY", {d.key_, value}}, rs);

    if(rs.has_failed())
        return {};

    return reply.get_integer(rs);
}

deepfw::redis::key::integer::type deepfw::redis::key::integer::increment(deepfw::core::result_status &rs)
{
    return this->increment(1, rs);
}
