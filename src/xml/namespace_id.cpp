#include "deepfw/xml/namespace_id.hpp"

struct DEEP_XMLLIBRARY_PRIVATE deep::xml::namespace_id::data
{
    std::string prefix_;
    std::string uri_;
};

deep::xml::namespace_id::namespace_id(const std::string &prefix, const std::string &uri)
{
    this->impl_->prefix_ = prefix;
    this->impl_->uri_ = uri;
}

deep::xml::namespace_id::namespace_id(const deep::xml::namespace_id &) = default;
deep::xml::namespace_id::~namespace_id() = default;

void deep::xml::namespace_id::set_prefix(const std::string &prefix)
{
    this->impl_->prefix_ = prefix;
}

std::string deep::xml::namespace_id::get_prefix() const
{
    return this->impl_->prefix_;
}

void deep::xml::namespace_id::set_uri(const std::string &uri)
{
    this->impl_->uri_ = uri;
}

std::string deep::xml::namespace_id::get_uri() const
{
    return this->impl_->uri_;
}

bool deep::xml::namespace_id::is_default() const
{
    return this->impl_->prefix_.empty();
}

deep::xml::namespace_id &deep::xml::namespace_id::operator=(const deep::xml::namespace_id &) = default;

bool deep::xml::operator==(const deep::xml::namespace_id &a, const deep::xml::namespace_id &b)
{
    return a.get_prefix() == b.get_prefix() && a.get_uri() == b.get_uri();
}

bool deep::xml::operator!=(const deep::xml::namespace_id &a, const deep::xml::namespace_id &b)
{
    return !(a == b);
}
