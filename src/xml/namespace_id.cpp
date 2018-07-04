#include "deepfw/xml/namespace_id.hpp"

namespace {

struct namespace_id_data
{
    std::string prefix_;
    std::string uri_;
    //const deep::xml::element * parent_;
};

}

DEEPFW_DEFINE_PIMPL(deep::xml::namespace_id, namespace_id_data)

/* private constructor */
deep::xml::namespace_id::namespace_id(const std::string &prefix, const std::string &uri)
{
    deepfw::core::pimpl::construct_data(this, prefix, uri);
}

deep::xml::namespace_id::namespace_id(const namespace_id &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::xml::namespace_id::namespace_id(namespace_id &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::xml::namespace_id::~namespace_id()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::xml::namespace_id::set_prefix(const std::string &prefix)
{
    DEEPFW_D(this);
    d.prefix_ = prefix;
}

std::string deep::xml::namespace_id::get_prefix() const
{
    DEEPFW_D(this);
    return d.prefix_;
}

void deep::xml::namespace_id::set_uri(const std::string &uri)
{
    DEEPFW_D(this);
    d.uri_ = uri;
}

std::string deep::xml::namespace_id::get_uri() const
{
    DEEPFW_D(this);
    return d.uri_;
}

//const deep::xml::element* deep::xml::namespace_id::get_parent() const
//{
//    DEEPFW_D(this);
//    return d.parent_;
//}

deep::xml::namespace_id& deep::xml::namespace_id::operator=(const namespace_id &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return *this;
}

deep::xml::namespace_id& deep::xml::namespace_id::operator=(namespace_id &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return *this;
}
