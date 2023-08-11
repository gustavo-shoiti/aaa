#include "deep/xml/attribute_range.hpp"
#include "deep/xml/result_category.hpp"
#include "deep/xml/detail/element_data.hpp"
#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_XML_VISIBILITY_HIDDEN mutable_attribute_range_data
{
    explicit constexpr mutable_attribute_range_data(deep::xml::detail::element_data *p) noexcept
        : element_data_(p)
    {
    }

    deep::xml::detail::element_data *element_data_;
};

}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::mutable_attribute_range::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<mutable_attribute_range_data *>;

    static auto &get_storage(deep::xml::mutable_attribute_range *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::xml::mutable_attribute_range *i) noexcept {
        return i->impl_;
    }
};

deep::xml::mutable_attribute_range::mutable_attribute_range()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::xml::mutable_attribute_range::mutable_attribute_range(deep::xml::detail::element_data &data) noexcept
    : mutable_attribute_range()
{
    auto &p = deep::core::pimpl::get(this);
    p = new mutable_attribute_range_data(&data);
}

deep::xml::mutable_attribute_range::mutable_attribute_range(const deep::xml::mutable_attribute_range &other) noexcept
    : mutable_attribute_range()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new mutable_attribute_range_data(*p_other.get());
    }
}

deep::xml::mutable_attribute_range::mutable_attribute_range(deep::xml::mutable_attribute_range &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::xml::mutable_attribute_range::~mutable_attribute_range()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::xml::mutable_attribute_range::swap(deep::xml::mutable_attribute_range &other) noexcept
{
   std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::xml::mutable_attribute_range::pointer deep::xml::mutable_attribute_range::append(const deep::xml::attribute &attr, deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->append_attribute(attr, rs);
}

deep::xml::mutable_attribute_range::pointer deep::xml::mutable_attribute_range::prepend(const deep::xml::attribute &attr, deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->prepend_attribute(attr, rs);
}

deep::xml::mutable_attribute_range::iterator deep::xml::mutable_attribute_range::insert(deep::xml::mutable_attribute_range::const_iterator pos,
                                                                                        const deep::xml::attribute &attr,
                                                                                        deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->insert_attribute(pos, attr, rs);
}

deep::xml::mutable_attribute_range::iterator deep::xml::mutable_attribute_range::erase(deep::xml::mutable_attribute_range::const_iterator pos, deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->erase_attribute(pos, rs);
}

void deep::xml::mutable_attribute_range::remove(const std::string &name, const std::string &ns_prefix, deep::core::result::stack &rs)
{
    auto it = this->find(name, ns_prefix);

    if(it == this->end())
        rs.assign(deep::xml::tree_result_code::attribute_not_found_t(), name, ns_prefix);
    else
        this->erase(it, rs);
}

deep::xml::mutable_attribute_range::iterator deep::xml::mutable_attribute_range::find(const std::string &name, const std::string &ns_prefix)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->find_attribute(name, ns_prefix);
}

deep::xml::mutable_attribute_range::const_iterator deep::xml::mutable_attribute_range::find(const std::string &name, const std::string &ns_prefix) const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->find_attribute(name, ns_prefix);
}

std::size_t deep::xml::mutable_attribute_range::size() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_count();
}

deep::xml::mutable_attribute_range::reference deep::xml::mutable_attribute_range::front()
{
    auto &p = deep::core::pimpl::get(this);

    return *p->element_data_->get_attribute_begin();
}

deep::xml::mutable_attribute_range::const_reference deep::xml::mutable_attribute_range::front() const
{
    auto &p = deep::core::pimpl::get(this);
        
    return *p->element_data_->get_attribute_begin();
}

deep::xml::mutable_attribute_range::reference deep::xml::mutable_attribute_range::back()
{
    auto &p = deep::core::pimpl::get(this);
        
    auto it = p->element_data_->get_attribute_end();

    --it;

    return *it;
}

deep::xml::mutable_attribute_range::const_reference deep::xml::mutable_attribute_range::back() const
{
    auto &p = deep::core::pimpl::get(this);

    auto it = p->element_data_->get_attribute_end();

    --it;

    return *it;
}

deep::xml::mutable_attribute_range::iterator deep::xml::mutable_attribute_range::begin() noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_begin();
}

deep::xml::mutable_attribute_range::const_iterator deep::xml::mutable_attribute_range::begin() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};
    
    return p->element_data_->get_attribute_begin();
}

deep::xml::mutable_attribute_range::const_iterator deep::xml::mutable_attribute_range::cbegin() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_begin();
}

deep::xml::mutable_attribute_range::reverse_iterator deep::xml::mutable_attribute_range::rbegin() noexcept
{
    return deep::xml::mutable_attribute_range::reverse_iterator(this->end());
}

deep::xml::mutable_attribute_range::const_reverse_iterator deep::xml::mutable_attribute_range::rbegin() const noexcept
{
    return this->crbegin();
}

deep::xml::mutable_attribute_range::const_reverse_iterator deep::xml::mutable_attribute_range::crbegin() const noexcept
{
    return deep::xml::mutable_attribute_range::const_reverse_iterator(this->cend());
}

deep::xml::mutable_attribute_range::iterator deep::xml::mutable_attribute_range::end() noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_end();
}

deep::xml::mutable_attribute_range::const_iterator deep::xml::mutable_attribute_range::end() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_end();
}

deep::xml::mutable_attribute_range::const_iterator deep::xml::mutable_attribute_range::cend() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_end();
}

deep::xml::mutable_attribute_range::reverse_iterator deep::xml::mutable_attribute_range::rend() noexcept
{
    return deep::xml::mutable_attribute_range::reverse_iterator(this->begin());
}

deep::xml::mutable_attribute_range::const_reverse_iterator deep::xml::mutable_attribute_range::rend() const noexcept
{
    return this->crend();
}

deep::xml::mutable_attribute_range::const_reverse_iterator deep::xml::mutable_attribute_range::crend() const noexcept
{
    return deep::xml::mutable_attribute_range::const_reverse_iterator(this->cbegin());
}

deep::xml::mutable_attribute_range &deep::xml::mutable_attribute_range::operator=(deep::xml::mutable_attribute_range && other) noexcept
{
    deep::xml::mutable_attribute_range(std::move(other)).swap(*this);
    return *this;
}

deep::xml::mutable_attribute_range &deep::xml::mutable_attribute_range::operator=(const deep::xml::mutable_attribute_range & other) noexcept
{
    deep::xml::mutable_attribute_range(other).swap(*this);
    return *this;
}


/* const_attribute_range*/
namespace {

struct DEEPBASE_XML_VISIBILITY_HIDDEN const_attribute_range_data
{
    explicit constexpr const_attribute_range_data(const deep::xml::detail::element_data *p) noexcept
        : element_data_(p)
    {
    }

    const deep::xml::detail::element_data *element_data_;
};

}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::const_attribute_range::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<const_attribute_range_data *>;

    static auto &get_storage(deep::xml::const_attribute_range *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::xml::const_attribute_range *i) noexcept {
        return i->impl_;
    }
};

deep::xml::const_attribute_range::const_attribute_range()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::xml::const_attribute_range::const_attribute_range(const deep::xml::detail::element_data &data) noexcept
    : const_attribute_range()
{
    auto &p = deep::core::pimpl::get(this);
    p = new const_attribute_range_data(&data);
}

deep::xml::const_attribute_range::const_attribute_range(const deep::xml::const_attribute_range &other) noexcept
    : const_attribute_range()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new const_attribute_range_data(*p_other.get());
    }
}

deep::xml::const_attribute_range::const_attribute_range(const deep::xml::mutable_attribute_range &other) noexcept
    : const_attribute_range()
{
    auto &other_p = deep::core::pimpl::get(&other);

    auto &p = deep::core::pimpl::get(this);
    p = new const_attribute_range_data(other_p->element_data_);
}

deep::xml::const_attribute_range::const_attribute_range(deep::xml::const_attribute_range &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::xml::const_attribute_range::~const_attribute_range()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::xml::const_attribute_range::swap(deep::xml::const_attribute_range &other) noexcept
{
   std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}


deep::xml::const_attribute_range::const_iterator deep::xml::const_attribute_range::find(const std::string &name, const std::string &ns_prefix) const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->find_attribute(name, ns_prefix);
}

std::size_t deep::xml::const_attribute_range::size() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_count();
}

deep::xml::const_attribute_range::const_reference deep::xml::const_attribute_range::front() const
{
    auto &p = deep::core::pimpl::get(this);

    return *p->element_data_->get_attribute_begin();
}

deep::xml::const_attribute_range::const_reference deep::xml::const_attribute_range::back() const
{
    auto &p = deep::core::pimpl::get(this);

    auto it = p->element_data_->get_attribute_end();

    --it;

    return *it;
}

deep::xml::const_attribute_range::const_iterator deep::xml::const_attribute_range::begin() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_begin();
}

deep::xml::const_attribute_range::const_iterator deep::xml::const_attribute_range::cbegin() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_begin();
}

deep::xml::const_attribute_range::const_reverse_iterator deep::xml::const_attribute_range::rbegin() const noexcept
{
    return this->crbegin();
}

deep::xml::const_attribute_range::const_reverse_iterator deep::xml::const_attribute_range::crbegin() const noexcept
{
    return deep::xml::const_attribute_range::const_reverse_iterator(this->cend());
}

deep::xml::const_attribute_range::const_iterator deep::xml::const_attribute_range::end() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_end();
}

deep::xml::const_attribute_range::const_iterator deep::xml::const_attribute_range::cend() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->element_data_->get_attribute_end();
}

deep::xml::const_attribute_range::const_reverse_iterator deep::xml::const_attribute_range::rend() const noexcept
{
    return this->crend();
}

deep::xml::const_attribute_range::const_reverse_iterator deep::xml::const_attribute_range::crend() const noexcept
{
    return deep::xml::const_attribute_range::const_reverse_iterator(this->cbegin());
}

deep::xml::const_attribute_range &deep::xml::const_attribute_range::operator=(deep::xml::const_attribute_range && other) noexcept
{
    deep::xml::const_attribute_range(std::move(other)).swap(*this);
    return *this;
}

deep::xml::const_attribute_range &deep::xml::const_attribute_range::operator=(const deep::xml::const_attribute_range & other) noexcept
{
    deep::xml::const_attribute_range(other).swap(*this);
    return *this;
}

deep::xml::const_attribute_range &deep::xml::const_attribute_range::operator=(const deep::xml::mutable_attribute_range &other) noexcept
{
    auto &p = deep::core::pimpl::get(this);

    auto &other_p = deep::core::pimpl::get(&other);

    p->element_data_ = other_p->element_data_;
    return *this;
}
