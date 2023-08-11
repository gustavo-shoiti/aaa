#include "deep/xml/cdata_section.hpp"
#include "deep/xml/detail/element_data.hpp"
#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_XML_VISIBILITY_HIDDEN cdata_section_data
{
    cdata_section_data() = default;
    cdata_section_data(cdata_section_data &&other) : contents_(std::move(other.contents_)) {}
    cdata_section_data(const cdata_section_data &other) : contents_(other.contents_) {}
    ~cdata_section_data() = default;

    cdata_section_data &operator=(cdata_section_data &&other) { this->contents_ = std::move(other.contents_); return *this; }
    cdata_section_data &operator=(const cdata_section_data &other) { this->contents_ = other.contents_; return *this; }

    std::string contents_;
    deep::xml::detail::element_data *element_data_ = nullptr;
};

}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::cdata_section::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<cdata_section_data *>;

    static auto &get_storage(deep::xml::cdata_section *i) noexcept {
        return i->impl_;
    }


    static const auto &get_storage(const deep::xml::cdata_section *i) noexcept {
        return i->impl_;
    }
};

deep::xml::cdata_section::cdata_section()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::xml::cdata_section::cdata_section(deep::xml::cdata_section &&other)
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::xml::cdata_section::cdata_section(const deep::xml::cdata_section &other)
    : cdata_section()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new cdata_section_data(*p_other.get());
    }
}

deep::xml::cdata_section::cdata_section(const std::string &contents)
    : cdata_section()
{
    this->set_contents(contents);
}

deep::xml::cdata_section::~cdata_section()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

std::string deep::xml::cdata_section::get_contents() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->contents_;
}

void deep::xml::cdata_section::set_contents(const std::string &value)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new cdata_section_data;

    p->contents_ = value;
}

deep::xml::element *deep::xml::cdata_section::get_parent_element() noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->element_data_ != nullptr)
        p->element_data_->get_element();

    return nullptr;
}

const deep::xml::element *deep::xml::cdata_section::get_parent_element() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->element_data_ != nullptr)
        p->element_data_->get_element();

    return nullptr;
}

void deep::xml::cdata_section::set_element_data(deep::xml::detail::element_data &e_data) noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new cdata_section_data;

    p->element_data_ = &e_data;
}

deep::xml::cdata_section &deep::xml::cdata_section::operator=(deep::xml::cdata_section &&other)
{
    deep::xml::cdata_section(std::move(other)).swap(*this);
    return *this;
}

deep::xml::cdata_section &deep::xml::cdata_section::operator=(const deep::xml::cdata_section &other)
{
    deep::xml::cdata_section(other).swap(*this);
    return *this;
}

void deep::xml::cdata_section::swap(deep::xml::cdata_section &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
