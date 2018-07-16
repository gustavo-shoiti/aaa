#include "deepfw/xml/cdata_section.hpp"

struct DEEP_XMLLIBRARY_PRIVATE deep::xml::cdata_section::data
{
    std::string contents_;
};

deep::xml::cdata_section::cdata_section() = default;
deep::xml::cdata_section::cdata_section(deep::xml::cdata_section &&) = default;
deep::xml::cdata_section::cdata_section(const deep::xml::cdata_section &) = default;

deep::xml::cdata_section::cdata_section(const std::string &contents)
{
    this->set_contents(contents);
}

deep::xml::cdata_section::~cdata_section() = default;

std::string deep::xml::cdata_section::get_contents() const
{
    return this->impl_->contents_;
}

void deep::xml::cdata_section::set_contents(const std::string &value)
{
    this->impl_->contents_ = value;
}

deep::xml::cdata_section &deep::xml::cdata_section::operator=(deep::xml::cdata_section &&) = default;
deep::xml::cdata_section &deep::xml::cdata_section::operator=(const deep::xml::cdata_section &) = default;
