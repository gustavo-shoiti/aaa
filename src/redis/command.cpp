#include "deepfw/redis/command.hpp"

namespace  {

struct command_data {
    std::string cmd_;
    std::vector<deepfw::redis::argument> arguments_;
};

}

DEEPFW_DEFINE_PIMPL(deepfw::redis::command, command_data)

deepfw::redis::command::command()
{
    deepfw::core::pimpl::construct_data(this);
}

deepfw::redis::command::command(const std::string &cmd, const std::vector<deepfw::redis::argument> &arguments)
{
    deepfw::core::pimpl::construct_data(this, cmd, arguments);
}

deepfw::redis::command::command(const deepfw::redis::command &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deepfw::redis::command::command(deepfw::redis::command &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deepfw::redis::command::~command()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deepfw::redis::command::set_cmd(const std::string &cmd)
{
    DEEPFW_D(this);
    d.cmd_ = cmd;
}

std::string deepfw::redis::command::get_cmd() const
{
    DEEPFW_D(this);
    return d.cmd_;
}

void deepfw::redis::command::set_arguments(const std::vector<deepfw::redis::argument> &arguments)
{
    DEEPFW_D(this);
    d.arguments_ = arguments;
}

std::vector<deepfw::redis::argument> deepfw::redis::command::get_arguments() const
{
    DEEPFW_D(this);
    return d.arguments_;
}

void deepfw::redis::command::append_argument(const deepfw::redis::argument &argument)
{
    DEEPFW_D(this);
    d.arguments_.push_back(argument);
}
