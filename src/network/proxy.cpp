#include "deep/network/proxy.hpp"

struct DEEPBASE_NETWORK_VISIBILITY_HIDDEN deep::network::proxy::data
{
    std::string host_;
    unsigned int port_;
    std::string user_;
    std::string password_;
};

deep::network::proxy::proxy() = default;
deep::network::proxy::~proxy() = default;
deep::network::proxy::proxy(const std::string &host, unsigned int port, const std::string &user, const std::string &password)
{
    this->impl_->host_ = host;
    this->impl_->port_ = port;
    this->impl_->user_ = user;
    this->impl_->password_ = password;
}

deep::network::proxy::proxy(deep::network::proxy &&) = default;
deep::network::proxy::proxy(const deep::network::proxy &) = default;
deep::network::proxy &deep::network::proxy::operator=(deep::network::proxy &&) = default;
deep::network::proxy &deep::network::proxy::operator=(const deep::network::proxy &) = default;

void deep::network::proxy::set_host(const std::string host)
{
    this->impl_->host_ = host;
}

std::string deep::network::proxy::get_host() const
{
    return this->impl_->host_;
}

void deep::network::proxy::set_port(unsigned int port)
{
    this->impl_->port_ = port;
}

unsigned int deep::network::proxy::get_port() const
{
    return this->impl_->port_;
}

void deep::network::proxy::set_user(const std::string &user)
{
    this->impl_->user_ = user;
}

std::string deep::network::proxy::get_user() const
{
    return this->impl_->user_;
}

void deep::network::proxy::set_password(const std::string &password)
{
    this->impl_->password_ = password;
}
std::string deep::network::proxy::get_password() const
{
    return this->impl_->password_;
}
