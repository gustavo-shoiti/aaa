#include "deepfw/redis/unix_connect.hpp"

namespace  {

struct unix_connect_data
{
    std::string path;
};

}

DEEPFW_DEFINE_PIMPL(deepfw::redis::unix_connect, unix_connect_data)

deepfw::redis::unix_connect::unix_connect(const std::string &path)
{
    deepfw::core::pimpl::construct_data(this, path);
}

deepfw::redis::unix_connect::~unix_connect()
{
    deepfw::core::pimpl::destruct_data(this);
}

std::string deepfw::redis::unix_connect::get_path() const
{
    DEEPFW_D(this);
    return d.path;
}
