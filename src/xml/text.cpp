#include "deep/xml/text.hpp"
#include "deep/xml/detail/element_data.hpp"

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::text::data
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

deep::xml::element *deep::xml::text::get_parent_element() noexcept
{
    if(this->impl_->element_data_ != nullptr)
        this->impl_->element_data_->get_element();

    return nullptr;
}

const deep::xml::element *deep::xml::text::get_parent_element() const noexcept
{
    if(this->impl_->element_data_ != nullptr)
        this->impl_->element_data_->get_element();

    return nullptr;
}

deep::xml::text &deep::xml::text::operator=(deep::xml::text &&) = default;
deep::xml::text &deep::xml::text::operator=(const deep::xml::text &) = default;

void deep::xml::text::set_element_data(deep::xml::detail::element_data &e_data) noexcept
{
    this->impl_->element_data_ = &e_data;
}
