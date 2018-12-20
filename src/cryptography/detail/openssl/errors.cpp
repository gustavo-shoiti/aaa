#include "deep/cryptography/detail/openssl/errors.hpp"
#include "deep/core/show_message_and_exit.hpp"

deep::cryptography::detail::openssl::errors::~errors()
{
}

deep::cryptography::detail::openssl::errors &deep::cryptography::detail::openssl::errors::instance() noexcept
{
    static deep::cryptography::detail::openssl::errors p;
    return p;
}

const char * deep::cryptography::detail::openssl::errors::get_name() const noexcept
{
    return "deepbase-cryptography-openssl";
}

const char * deep::cryptography::detail::openssl::errors::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case generic.get_value():
        return "Ocorreu um erro interno na openssl";
    }

    this->item_not_found();
}

deep::core::result::category::id_value deep::cryptography::detail::openssl::errors::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::result::category::id_value>(&p);
}

deep::core::result::status_item deep::cryptography::detail::openssl::errors::create_generic(const std::unordered_map<std::string, std::string> &arguments) noexcept
{
    deep::core::result::status_item item(generic);
    item.set_arguments(arguments);
    return item;
}
