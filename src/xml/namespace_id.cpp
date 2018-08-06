#include "deepfw/xml/namespace_id.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/status_code.hpp"
#include "deepfw/xml/detail/element_data.hpp"
#include "deepfw/xml/detail/namespace_data.hpp"

struct DEEP_XMLLIBRARY_PRIVATE deep::xml::namespace_id::data : public deep::xml::detail::namespace_data
{
    explicit data(deep::xml::detail::namespace_data &&base_data)
        : deep::xml::detail::namespace_data(std::move(base_data)),
          element_data_(nullptr)
    {
    }

    data(data &&) = delete;
    data(const data &) = delete;
    ~data() = default;

    data &operator=(data &&) = delete;
    data &operator=(const data &) = delete;

    deep::xml::detail::element_data *element_data_;
};

deep::xml::namespace_id::namespace_id(const std::string &prefix, const std::string &uri)
    : impl_(deepfw::core::in_place, deep::xml::detail::namespace_data(prefix, uri))
{
}

deep::xml::namespace_id::namespace_id(const deep::xml::namespace_id &other)
    : impl_(deepfw::core::in_place, deep::xml::detail::namespace_data(*other.impl_))
{
}

deep::xml::namespace_id::~namespace_id() = default;

void deep::xml::namespace_id::set_prefix(const std::string &prefix, deepfw::core::result_status &rs)
{
    if(this->impl_->element_data_ != nullptr)
        this->impl_->element_data_->set_namespace_prefix(*this->impl_, prefix, rs);
    else
        this->impl_->prefix_ = prefix;
}

std::string deep::xml::namespace_id::get_prefix() const
{
    return this->impl_->prefix_;
}

void deep::xml::namespace_id::set_uri(const std::string &uri)
{
    this->impl_->uri_ = uri;
}

std::string deep::xml::namespace_id::get_uri() const
{
    return this->impl_->uri_;
}

bool deep::xml::namespace_id::is_default() const
{
    return this->impl_->prefix_.empty();
}

deep::xml::element *deep::xml::namespace_id::get_parent_element() noexcept
{
    if(this->impl_->element_data_ != nullptr)
        return this->impl_->element_data_->get_element();

    return nullptr;
}

const deep::xml::element *deep::xml::namespace_id::get_parent_element() const noexcept
{
    if(this->impl_->element_data_ != nullptr)
        return this->impl_->element_data_->get_element();

    return nullptr;
}

deep::xml::namespace_id &deep::xml::namespace_id::operator=(const deep::xml::namespace_id &other)
{
    deepfw::core::result_status rs;

    this->set_prefix(other.get_prefix(), rs);

    if(rs.has_failed()) {
        /* FIXME: abort */
    }

    this->set_uri(other.get_uri());

    return *this;
}

void deep::xml::namespace_id::set_element_data(deep::xml::detail::element_data &e_data)
{
    if(this->impl_->element_data_ != nullptr) {
        /* FIXME: abort, esta função não pode ser chamada em um namespace que já esteja associado a um elemento */
    }

    this->impl_->element_data_ = &e_data;
}

bool deep::xml::operator==(const deep::xml::namespace_id &a, const deep::xml::namespace_id &b)
{
    return a.get_prefix() == b.get_prefix() && a.get_uri() == b.get_uri();
}

bool deep::xml::operator!=(const deep::xml::namespace_id &a, const deep::xml::namespace_id &b)
{
    return !(a == b);
}
