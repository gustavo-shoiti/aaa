#include "deepfw/redis/key/string.hpp"
#include "deepfw/redis/command.hpp"

#include "deepfw/redis/detail/key_data.hpp"

#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/utility.hpp"

DEEPFW_DEFINE_PIMPL(deepfw::redis::key::string, deepfw::redis::detail::key_data)

deepfw::redis::key::string::string(deepfw::redis::context &context, const std::string &key)
{
    deepfw::core::pimpl::construct_data(this, context, key);
}

deepfw::redis::key::string::string(const deepfw::redis::key::string &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deepfw::redis::key::string::string(deepfw::redis::key::string &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deepfw::redis::key::string::~string()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deepfw::redis::key::string::set(const type &value, const std::chrono::milliseconds &timeout, deepfw::core::result_status &rs)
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

void deepfw::redis::key::string::set(const type &value, deepfw::core::result_status &rs)
{
    this->set(value, std::chrono::milliseconds::zero(), rs);
}

deepfw::redis::key::string::type deepfw::redis::key::string::get(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);
    auto reply = d.context_.execute({"GET", {d.key_}}, rs);

    if(rs.has_failed())
        return {};

    return reply.get_value(rs);
}

deepfw::redis::key::string::type::size_type deepfw::redis::key::string::length(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);

    auto reply = d.context_.execute({"STRLEN", {d.key_}}, rs);

    if(rs.has_failed())
        return {};

    return deepfw::core::adjust_integral<deepfw::redis::key::string::type::size_type>(reply.get_integer(rs));
}

bool deepfw::redis::key::string::exists(deepfw::core::result_status &rs) const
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

void deepfw::redis::key::string::remove(deepfw::core::result_status &rs) const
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
