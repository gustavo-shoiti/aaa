#include "deepfw/xml/text.hpp"

struct DEEP_XMLLIBRARY_PRIVATE deep::xml::text::data
{
    std::string contents_;
};

deep::xml::text::text() = default;
deep::xml::text::text(deep::xml::text &&) = default;
deep::xml::text::text(const deep::xml::text &) = default;

deep::xml::text::text(const std::string &contents)
{
    this->set_contents(contents);
}

deep::xml::text::~text() = default;

std::string deep::xml::text::get_contents() const
{
    return this->impl_->contents_;
}

void deep::xml::text::set_contents(const std::string &value)
{
    this->impl_->contents_ = value;
}

deep::xml::text &deep::xml::text::operator=(deep::xml::text &&) = default;
deep::xml::text &deep::xml::text::operator=(const deep::xml::text &) = default;
