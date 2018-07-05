#include "deepfw/xml/cdata_section.hpp"

namespace {

struct cdata_section_data {
    std::string contents_;
};

}

DEEPFW_DEFINE_PIMPL(deep::xml::cdata_section, cdata_section_data)

deep::xml::cdata_section::cdata_section()
{
    deepfw::core::pimpl::construct_data(this);
}

deep::xml::cdata_section::cdata_section(const std::string &contents)
{
    deepfw::core::pimpl::construct_data(this, contents);
}

deep::xml::cdata_section::cdata_section(const cdata_section &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::xml::cdata_section::cdata_section(cdata_section &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::xml::cdata_section::~cdata_section()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::xml::cdata_section::set_contents(const std::string &contents)
{
    DEEPFW_D(this);
    d.contents_ = contents;
}

std::string deep::xml::cdata_section::get_contents() const
{
    DEEPFW_D(this);
    return d.contents_;
}

deep::xml::cdata_section& deep::xml::cdata_section::operator=(const deep::xml::cdata_section &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return *this;
}

deep::xml::cdata_section& deep::xml::cdata_section::operator=(deep::xml::cdata_section &&other)
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return *this;
}
