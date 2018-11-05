#include "deep/xml/cdata_section.hpp"
#include "deep/xml/detail/element_data.hpp"

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::cdata_section::data
{
    data() = default;
    data(data &&other) : contents_(std::move(other.contents_)) {}
    data(const data &other) : contents_(other.contents_) {}
    ~data() = default;

    data &operator=(data &&other) { this->contents_ = std::move(other.contents_); return *this; }
    data &operator=(const data &other) { this->contents_ = other.contents_; return *this; }

    std::string contents_;
    deep::xml::detail::element_data *element_data_ = nullptr;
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

deep::xml::element *deep::xml::cdata_section::get_parent_element() noexcept
{
    if(this->impl_->element_data_ != nullptr)
        this->impl_->element_data_->get_element();

    return nullptr;
}

const deep::xml::element *deep::xml::cdata_section::get_parent_element() const noexcept
{
    if(this->impl_->element_data_ != nullptr)
        this->impl_->element_data_->get_element();

    return nullptr;
}

deep::xml::cdata_section &deep::xml::cdata_section::operator=(deep::xml::cdata_section &&) = default;
deep::xml::cdata_section &deep::xml::cdata_section::operator=(const deep::xml::cdata_section &) = default;

void deep::xml::cdata_section::set_element_data(deep::xml::detail::element_data &e_data) noexcept
{
    this->impl_->element_data_ = &e_data;
}
