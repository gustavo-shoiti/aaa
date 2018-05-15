#ifndef __DEEPFW_REDIS_COMMAND_HPP_INCLUDED
#define __DEEPFW_REDIS_COMMAND_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/variant.hpp"

#include <string>
#include <vector>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {

/* FIXME: criar arquivo para manter este tipo */
typedef deepfw::core::variant<
            std::string,
            long long,
            deepfw::core::byte_array> argument;

class DEEPFW_REDISLIBRARY_PUBLIC command
{
    DEEPFW_DECLARE_PIMPL(command)
public:

    command();
    command(const std::string &cmd, const std::vector<deepfw::redis::argument> &arguments);
    command(const deepfw::redis::command &other);
    command(deepfw::redis::command &&other);
    ~command();

    void set_cmd(const std::string &cmd);
    std::string get_cmd() const;

    void set_arguments(const std::vector<deepfw::redis::argument> &arguments);
    std::vector<deepfw::redis::argument> get_arguments() const;

    void append_argument(const deepfw::redis::argument &argument);
};

} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_COMMAND_HPP_INCLUDED */
