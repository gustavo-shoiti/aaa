#include "deep/xml/namespace_id.hpp"
#include "deep/xml/element.hpp"
#include "deep/xml/result_category.hpp"
#include "deep/xml/detail/element_data.hpp"
#include "deep/xml/detail/namespace_data.hpp"

#include "deep/core/show_message_and_exit.hpp"

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::namespace_id::data : public deep::xml::detail::namespace_data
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
    : impl_(deep::core::in_place_t(), deep::xml::detail::namespace_data(prefix, uri))
{
}

deep::xml::namespace_id::namespace_id(const deep::xml::namespace_id &other)
    : impl_(deep::core::in_place_t(), deep::xml::detail::namespace_data(other.impl_->prefix_, other.impl_->uri_))
{
}

deep::xml::namespace_id::~namespace_id() = default;

void deep::xml::namespace_id::set_prefix(const std::string &prefix, deep::core::result::stack &rs)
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
    deep::core::result::stack rs;

    this->set_prefix(other.get_prefix(), rs);

    if(rs.has_failed())
        deep::core::show_message_and_exit("Erro ao obter o prefixo do namespace na atribuição", 1);

    this->set_uri(other.get_uri());

    return *this;
}

void deep::xml::namespace_id::set_element_data(deep::xml::detail::element_data &e_data)
{
    if(this->impl_->element_data_ != nullptr)
        deep::core::show_message_and_exit("Já existe um element associado ao namespace", 1);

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
