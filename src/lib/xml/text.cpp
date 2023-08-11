#include "deep/xml/text.hpp"
#include "deep/xml/detail/element_data.hpp"
#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_XML_VISIBILITY_HIDDEN text_data
{
    text_data() = default;
    text_data(text_data &&other) : contents_(std::move(other.contents_)) {}
    text_data(const text_data &other) : contents_(other.contents_) {}
    ~text_data() = default;

    text_data &operator=(text_data &&other) { this->contents_ = std::move(other.contents_); return *this; }
    text_data &operator=(const text_data &other) { this->contents_ = other.contents_; return *this; }

    std::string contents_;
    deep::xml::detail::element_data *element_data_ = nullptr;
};

}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::text::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<text_data *>;

    static auto &get_storage(deep::xml::text *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::xml::text *i) noexcept {
        return i->impl_;
    }
};

deep::xml::text::text()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::xml::text::text(deep::xml::text &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::xml::text::text(const deep::xml::text &other)
    : text()
{ 
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new text_data(*p_other.get());
    }

}

deep::xml::text::text(const std::string &contents)
    : text()
{
    this->set_contents(contents);
}

deep::xml::text::~text() = default;

std::string deep::xml::text::get_contents() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr) {
        return {};
    }

    return p->contents_;

}

void deep::xml::text::set_contents(const std::string &value)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr) {
        p = new text_data;
    }

    p->contents_ = value;
}

deep::xml::element *deep::xml::text::get_parent_element() noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr) {
        return nullptr;
    }

    if (p->element_data_ != nullptr)
        p->element_data_->get_element();

    return nullptr;
}

const deep::xml::element *deep::xml::text::get_parent_element() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr) {
        return {};
    }

    if (p->element_data_ != nullptr)
        p->element_data_->get_element();

    return nullptr;
}

void deep::xml::text::set_element_data(deep::xml::detail::element_data &e_data) noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr) {
        p = new text_data;
    }

    p->element_data_ = &e_data;
}

deep::xml::text &deep::xml::text::operator=(const deep::xml::text &other)
{
    deep::xml::text(other).swap(*this);
    return *this;
}

deep::xml::text &deep::xml::text::operator=(deep::xml::text &&other) noexcept
{
    deep::xml::text(std::move(other)).swap(*this);
    return *this;
}

void deep::xml::text::swap(deep::xml::text &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
    