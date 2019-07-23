#include "deep/network/proxy.hpp"

struct DEEPBASE_NETWORK_VISIBILITY_HIDDEN deep::network::proxy::data
{
    data() noexcept = default;
    data(deep::core::string_view host, unsigned int port, deep::core::string_view user, deep::core::string_view password)
        : host_(host),
          port_(port),
          user_(user),
          password_(password)
    {
    }

    static data *ensure_created(deep::core::pimpl_ptr<data> &p) {
        if(p != nullptr)
            return p.get();

        return p.emplace();
    }

    std::string host_;
    unsigned int port_;
    std::string user_;
    std::string password_;
};

deep::network::proxy::proxy() noexcept = default;
deep::network::proxy::proxy(deep::network::proxy &&) noexcept = default;

deep::network::proxy::proxy(const deep::network::proxy &other)
    : proxy()
{
    if(other.impl_ != nullptr)
        this->impl_.emplace(*other.impl_);
}

deep::network::proxy::proxy(deep::core::string_view host, unsigned int port, deep::core::string_view user, deep::core::string_view password)
    : impl_(deep::core::in_place_t{}, host, port, user, password)
{
}

deep::network::proxy::~proxy() = default;

void deep::network::proxy::swap(deep::network::proxy &other) noexcept
{
    using std::swap;

    swap(this->impl_, other.impl_);
}

void deep::network::proxy::set_host(deep::core::string_view host)
{
    deep::network::proxy::data::ensure_created(this->impl_)->host_ = host;
}

std::string deep::network::proxy::get_host() const
{
    if(this->impl_ == nullptr)
        return {};

    return this->impl_->host_;
}

void deep::network::proxy::set_port(unsigned int port)
{
    deep::network::proxy::data::ensure_created(this->impl_)->port_ = port;
}

unsigned int deep::network::proxy::get_port() const
{
    if(this->impl_ == nullptr)
        return 0;

    return this->impl_->port_;
}

void deep::network::proxy::set_user(deep::core::string_view user)
{
    deep::network::proxy::data::ensure_created(this->impl_)->user_ = user;
}

std::string deep::network::proxy::get_user() const
{
    if(this->impl_ == nullptr)
        return {};

    return this->impl_->user_;
}

void deep::network::proxy::set_password(deep::core::string_view password)
{
    deep::network::proxy::data::ensure_created(this->impl_)->password_ = password;
}

std::string deep::network::proxy::get_password() const
{
    if(this->impl_ == nullptr)
        return {};

    return this->impl_->password_;
}

deep::network::proxy &deep::network::proxy::operator=(deep::network::proxy &&) noexcept = default;

deep::network::proxy &deep::network::proxy::operator=(const deep::network::proxy &other)
{
    deep::network::proxy tmp(other);
    this->swap(tmp);
    return *this;
}
