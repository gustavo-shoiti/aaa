#include "deep/xml/node_range.hpp"
#include "deep/xml/detail/element_data.hpp"

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::mutable_node_range::data
{
    explicit constexpr data(deep::xml::detail::element_data *p) noexcept
        : element_data_(p)
    {
    }

    deep::xml::detail::element_data *element_data_;
};

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::const_node_range::data
{
    explicit constexpr data(const deep::xml::detail::element_data *p) noexcept
        : element_data_(p)
    {
    }

    const deep::xml::detail::element_data *element_data_;
};

deep::xml::mutable_node_range::mutable_node_range(deep::xml::detail::element_data &data) noexcept
    : impl_(deep::xml::mutable_node_range::data(&data))
{

}

deep::xml::mutable_node_range::mutable_node_range(deep::xml::mutable_node_range &&) noexcept = default;
deep::xml::mutable_node_range::mutable_node_range(const deep::xml::mutable_node_range &) noexcept = default;
deep::xml::mutable_node_range::~mutable_node_range() = default;

void deep::xml::mutable_node_range::swap(deep::xml::mutable_node_range &other) noexcept
{
    using std::swap;
    swap(this->impl_->element_data_, other.impl_->element_data_);
}

deep::xml::text *deep::xml::mutable_node_range::append(deep::xml::text &&t)
{
    return this->impl_->element_data_->append_node(std::move(t));
}

deep::xml::text *deep::xml::mutable_node_range::append(const deep::xml::text &t)
{
    return this->impl_->element_data_->append_node(t);
}

deep::xml::cdata_section *deep::xml::mutable_node_range::append(deep::xml::cdata_section &&cdata)
{
    return this->impl_->element_data_->append_node(std::move(cdata));
}

deep::xml::cdata_section *deep::xml::mutable_node_range::append(const deep::xml::cdata_section &cdata)
{
    return this->impl_->element_data_->append_node(cdata);
}

deep::xml::element *deep::xml::mutable_node_range::append(deep::xml::element &&e)
{
    return this->impl_->element_data_->append_node(std::move(e));
}

deep::xml::element *deep::xml::mutable_node_range::append(const deep::xml::element &e)
{
    return this->impl_->element_data_->append_node(e);
}

deep::xml::text *deep::xml::mutable_node_range::prepend(deep::xml::text &&t)
{
    return this->impl_->element_data_->prepend_node(std::move(t));
}

deep::xml::text *deep::xml::mutable_node_range::prepend(const deep::xml::text &t)
{
    return this->impl_->element_data_->prepend_node(t);
}

deep::xml::cdata_section *deep::xml::mutable_node_range::prepend(deep::xml::cdata_section &&cdata)
{
    return this->impl_->element_data_->prepend_node(std::move(cdata));
}

deep::xml::cdata_section *deep::xml::mutable_node_range::prepend(const deep::xml::cdata_section &cdata)
{
    return this->impl_->element_data_->prepend_node(cdata);
}

deep::xml::element *deep::xml::mutable_node_range::prepend(deep::xml::element &&e)
{
    return this->impl_->element_data_->prepend_node(std::move(e));
}

deep::xml::element *deep::xml::mutable_node_range::prepend(const deep::xml::element &e)
{
    return this->impl_->element_data_->prepend_node(e);
}

deep::xml::mutable_node_range::iterator deep::xml::mutable_node_range::insert(deep::xml::mutable_node_range::const_iterator pos, deep::xml::text &&t)
{
    return this->impl_->element_data_->insert_node(pos, std::move(t));
}

deep::xml::mutable_node_range::iterator deep::xml::mutable_node_range::insert(deep::xml::mutable_node_range::const_iterator pos, const deep::xml::text &t)
{
    return this->impl_->element_data_->insert_node(pos, t);
}

deep::xml::mutable_node_range::iterator deep::xml::mutable_node_range::insert(deep::xml::mutable_node_range::const_iterator pos, deep::xml::cdata_section &&cdata)
{
    return this->impl_->element_data_->insert_node(pos, std::move(cdata));
}

deep::xml::mutable_node_range::iterator deep::xml::mutable_node_range::insert(deep::xml::mutable_node_range::const_iterator pos, const deep::xml::cdata_section &cdata)
{
    return this->impl_->element_data_->insert_node(pos, cdata);
}

deep::xml::mutable_node_range::iterator deep::xml::mutable_node_range::insert(deep::xml::mutable_node_range::const_iterator pos, deep::xml::element &&e)
{
    return this->impl_->element_data_->insert_node(pos, std::move(e));
}

deep::xml::mutable_node_range::iterator deep::xml::mutable_node_range::insert(deep::xml::mutable_node_range::const_iterator pos, const deep::xml::element &e)
{
    return this->impl_->element_data_->insert_node(pos, e);
}

std::size_t deep::xml::mutable_node_range::size() const noexcept
{
    return this->impl_->element_data_->get_node_count();
}

deep::xml::mutable_node_range::reference deep::xml::mutable_node_range::front()
{
    return *this->impl_->element_data_->get_node_begin();
}

deep::xml::mutable_node_range::const_reference deep::xml::mutable_node_range::front() const
{
    return *this->impl_->element_data_->get_node_end();
}

deep::xml::mutable_node_range::reference deep::xml::mutable_node_range::back()
{
    auto it = this->impl_->element_data_->get_node_end();

    --it;

    return *it;
}

deep::xml::mutable_node_range::const_reference deep::xml::mutable_node_range::back() const
{
    auto it = this->impl_->element_data_->get_node_end();

    --it;

    return *it;
}

deep::xml::mutable_node_range::iterator deep::xml::mutable_node_range::begin() noexcept
{
    return this->impl_->element_data_->get_node_begin();
}

deep::xml::mutable_node_range::const_iterator deep::xml::mutable_node_range::begin() const noexcept
{
    return this->impl_->element_data_->get_node_begin();
}

deep::xml::mutable_node_range::const_iterator deep::xml::mutable_node_range::cbegin() const noexcept
{
    return this->impl_->element_data_->get_node_begin();
}

deep::xml::mutable_node_range::reverse_iterator deep::xml::mutable_node_range::rbegin() noexcept
{
    return deep::xml::mutable_node_range::reverse_iterator(this->end());
}

deep::xml::mutable_node_range::const_reverse_iterator deep::xml::mutable_node_range::rbegin() const noexcept
{
    return this->crbegin();
}

deep::xml::mutable_node_range::const_reverse_iterator deep::xml::mutable_node_range::crbegin() const noexcept
{
    return deep::xml::mutable_node_range::const_reverse_iterator(this->cend());
}

deep::xml::mutable_node_range::iterator deep::xml::mutable_node_range::end() noexcept
{
    return this->impl_->element_data_->get_node_end();
}

deep::xml::mutable_node_range::const_iterator deep::xml::mutable_node_range::end() const noexcept
{
    return this->impl_->element_data_->get_node_end();
}

deep::xml::mutable_node_range::const_iterator deep::xml::mutable_node_range::cend() const noexcept
{
    return this->impl_->element_data_->get_node_end();
}

deep::xml::mutable_node_range::reverse_iterator deep::xml::mutable_node_range::rend() noexcept
{
    return deep::xml::mutable_node_range::reverse_iterator(this->begin());
}

deep::xml::mutable_node_range::const_reverse_iterator deep::xml::mutable_node_range::rend() const noexcept
{
    return this->crend();
}

deep::xml::mutable_node_range::const_reverse_iterator deep::xml::mutable_node_range::crend() const noexcept
{
    return deep::xml::mutable_node_range::const_reverse_iterator(this->cbegin());
}

deep::xml::mutable_node_range::iterator deep::xml::mutable_node_range::erase(deep::xml::mutable_node_range::const_iterator pos)
{
    return this->impl_->element_data_->erase_node(pos);
}

deep::xml::mutable_node_range &deep::xml::mutable_node_range::operator=(deep::xml::mutable_node_range &&) noexcept = default;
deep::xml::mutable_node_range &deep::xml::mutable_node_range::operator=(const deep::xml::mutable_node_range &) noexcept = default;

deep::xml::const_node_range::const_node_range(const deep::xml::detail::element_data &data) noexcept
    : impl_(deep::xml::const_node_range::data(&data))
{
}

deep::xml::const_node_range::const_node_range(const deep::xml::mutable_node_range &other) noexcept
    : impl_(deep::xml::const_node_range::data(other.impl_->element_data_))
{
}

std::size_t deep::xml::const_node_range::size() const noexcept
{
    return this->impl_->element_data_->get_node_count();
}

deep::xml::const_node_range::const_node_range(deep::xml::const_node_range &&) noexcept = default;
deep::xml::const_node_range::const_node_range(const deep::xml::const_node_range &) noexcept = default;
deep::xml::const_node_range::~const_node_range() = default;

void deep::xml::const_node_range::swap(deep::xml::const_node_range &other) noexcept
{
    using std::swap;
    swap(this->impl_->element_data_, other.impl_->element_data_);
}

deep::xml::const_node_range::const_reference deep::xml::const_node_range::front() const
{
    return *this->impl_->element_data_->get_node_begin();
}

deep::xml::const_node_range::const_reference deep::xml::const_node_range::back() const
{
    auto it = this->impl_->element_data_->get_node_end();

    --it;

    return *it;
}

deep::xml::const_node_range::const_iterator deep::xml::const_node_range::begin() const noexcept
{
    return this->impl_->element_data_->get_node_begin();
}

deep::xml::const_node_range::const_iterator deep::xml::const_node_range::cbegin() const noexcept
{
    return this->impl_->element_data_->get_node_begin();
}

deep::xml::const_node_range::const_reverse_iterator deep::xml::const_node_range::rbegin() const noexcept
{
    return this->crbegin();
}

deep::xml::const_node_range::const_reverse_iterator deep::xml::const_node_range::crbegin() const noexcept
{
    return deep::xml::const_node_range::const_reverse_iterator(this->cend());
}

deep::xml::const_node_range::const_iterator deep::xml::const_node_range::end() const noexcept
{
    return this->impl_->element_data_->get_node_end();
}

deep::xml::const_node_range::const_iterator deep::xml::const_node_range::cend() const noexcept
{
    return this->impl_->element_data_->get_node_end();
}

deep::xml::const_node_range::const_reverse_iterator deep::xml::const_node_range::rend() const noexcept
{
    return this->crend();
}

deep::xml::const_node_range::const_reverse_iterator deep::xml::const_node_range::crend() const noexcept
{
    return deep::xml::const_node_range::const_reverse_iterator(this->cbegin());
}

deep::xml::const_node_range &deep::xml::const_node_range::operator=(deep::xml::const_node_range &&) noexcept = default;
deep::xml::const_node_range &deep::xml::const_node_range::operator=(const deep::xml::const_node_range &) noexcept = default;

deep::xml::const_node_range &deep::xml::const_node_range::operator=(const deep::xml::mutable_node_range &other) noexcept
{
    this->impl_->element_data_ = other.impl_->element_data_;
    return *this;
}
