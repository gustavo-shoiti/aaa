#include "deep/cryptography/detail/openssl/errors.hpp"

deep::cryptography::detail::openssl::errors::~errors()
{
}

const char *deep::cryptography::detail::openssl::errors::get_name() const noexcept
{
    return "deepbase-cryptography-openssl";
}

const char *deep::cryptography::detail::openssl::errors::get_message(int value) const noexcept
{
    switch(value) {
    case deep::cryptography::detail::openssl::errors::generic_t::get_value():
        return "OpenSSL internal error";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::cryptography::detail::openssl::errors::create(deep::core::result::stack::item &, errors::generic_t) const {}
void deep::cryptography::detail::openssl::errors::create(deep::core::result::stack::item &i, deep::cryptography::detail::openssl::errors::generic_t, const std::unordered_map<std::string, std::string> &arguments) const
{
    for(const auto &a : arguments)
        i.set_argument(a.first, a.second);
}


const deep::cryptography::detail::openssl::errors &deep::cryptography::detail::openssl::errors::instance() noexcept
{
    static deep::cryptography::detail::openssl::errors cat;
    return cat;
}
