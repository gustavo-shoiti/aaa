#include "deepfw/xml/text.hpp"

namespace {

struct text_data {
    std::string contents_;
};

}

DEEPFW_DEFINE_PIMPL(deep::xml::text, text_data)

deep::xml::text::text()
{
    deepfw::core::pimpl::construct_data(this);
}

deep::xml::text::text(const std::string &contents)
{
    deepfw::core::pimpl::construct_data(this, contents);
}

deep::xml::text::text(const text &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::xml::text::text(text &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::xml::text::~text()
{
    deepfw::core::pimpl::destruct_data(this);
}

std::string deep::xml::text::get_contents() const
{
    DEEPFW_D(this);
    return d.contents_;
}

void deep::xml::text::set_contents(const std::string &contents)
{
    DEEPFW_D(this);
    d.contents_ = contents;
}

deep::xml::text& deep::xml::text::operator=(const deep::xml::text &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return *this;
}

deep::xml::text& deep::xml::text::operator=(deep::xml::text &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return *this;
}
