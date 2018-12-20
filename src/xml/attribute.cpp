#include "deep/xml/attribute.hpp"
#include "deep/xml/detail/attribute_data.hpp"
#include "deep/xml/detail/element_data.hpp"

#include "deep/core/optional.hpp"

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::attribute::data : public deep::xml::detail::attribute_data
{
    explicit data(const std::string &name, const std::string &value)
        : deep::xml::detail::attribute_data(name, value),
          element_data_(nullptr)
    {
    }

    data(data &&) = delete;
    data(const data &) = delete;
    ~data() = default;

    bool is_associated_to_an_element() const noexcept {
        return this->element_data_ != nullptr;
    }

    deep::core::optional<deep::xml::namespace_id> get_namespace_for_fallback() const {
        if(!this->is_associated_to_an_element())
            return this->fallback_namespace_;

        if(this->namespace_ != nullptr)
            return *this->namespace_;

        return deep::core::nullopt;
    }

    data &operator=(data &&) = delete;
    data &operator=(const data &) = delete;

    deep::xml::detail::element_data *element_data_;
    deep::core::optional<deep::xml::namespace_id> fallback_namespace_;
};

deep::xml::attribute::attribute(const std::string &name, const std::string &value)
    : impl_(deep::core::in_place_t(), name, value)
{
}

deep::xml::attribute::attribute(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns)
    : attribute(name, value)
{
    this->impl_->fallback_namespace_ = ns;
}

deep::xml::attribute::attribute(const deep::xml::attribute &other)
    : impl_(deep::core::in_place_t(), other.get_name(), other.get_value())
{
    this->impl_->fallback_namespace_ = other.impl_->get_namespace_for_fallback();
}

deep::xml::attribute::~attribute() = default;

void deep::xml::attribute::assign(const std::string &name, const std::string &value, deep::core::result::status &rs)
{
    this->set_name(name, rs);

    if(rs.has_succedded())
        this->set_value(value);
}

void deep::xml::attribute::assign(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns, deep::core::result::status &rs)
{
    if(this->impl_->is_associated_to_an_element()) {
        this->impl_->element_data_->set_attribute_name_and_namespace(*this->impl_, name, ns, rs);

        if(rs.has_succedded()) {
            this->set_value(value);
            this->impl_->fallback_namespace_ = deep::core::nullopt;
        }
    } else {
        this->impl_->name_ = name;
        this->impl_->value_ = value;
        this->impl_->fallback_namespace_ = ns;
    }
}

void deep::xml::attribute::set_name(const std::string &name, deep::core::result::status &rs)
{
    if(this->impl_->is_associated_to_an_element())
        this->impl_->element_data_->set_attribute_name(*this->impl_, name, rs);
    else
        this->impl_->name_ = name;
}

std::string deep::xml::attribute::get_name() const
{
    return this->impl_->name_;
}

void deep::xml::attribute::set_value(const std::string &value)
{
    this->impl_->value_ = value;
}

std::string deep::xml::attribute::get_value() const
{
    return this->impl_->value_;
}

void deep::xml::attribute::set_namespace(const deep::xml::namespace_id &ns, deep::core::result::status &rs)
{
    if(this->impl_->is_associated_to_an_element()) {
        this->impl_->element_data_->set_attribute_namespace(*this->impl_, ns, rs);

        if(rs.has_succedded())
            this->impl_->fallback_namespace_ = deep::core::nullopt;
    } else {
        this->impl_->fallback_namespace_ = ns;
    }
}

deep::xml::namespace_id *deep::xml::attribute::get_namespace()
{
    if(this->impl_->is_associated_to_an_element())
        return this->impl_->namespace_;
    else if(this->impl_->fallback_namespace_.has_value())
        return &this->impl_->fallback_namespace_.value();

    return nullptr;
}

const deep::xml::namespace_id *deep::xml::attribute::get_namespace() const
{
    if(this->impl_->is_associated_to_an_element())
        return this->impl_->namespace_;
    else if(this->impl_->fallback_namespace_.has_value())
        return &this->impl_->fallback_namespace_.value();

    return nullptr;
}

deep::xml::element *deep::xml::attribute::get_parent_element() noexcept
{
    if(this->impl_->is_associated_to_an_element())
        return this->impl_->element_data_->get_element();

    return nullptr;
}

const deep::xml::element *deep::xml::attribute::get_parent_element() const noexcept
{
    if(this->impl_->is_associated_to_an_element())
        return this->impl_->element_data_->get_element();

    return nullptr;
}

deep::xml::attribute &deep::xml::attribute::operator=(const deep::xml::attribute &other)
{
    const deep::xml::namespace_id *other_ns = other.get_namespace();
    deep::core::result::status rs;

    if(other_ns != nullptr)
        this->assign(other.get_name(), other.get_value(), *other_ns, rs);
    else
        this->assign(other.get_name(), other.get_value(), rs);

    if(rs.has_failed())
        deep::core::show_message_and_exit(1, "Falha no processo de atribuição de um objeto 'deep::xml::attribute': %s", rs.get_top().get_message());

    return *this;
}

void deep::xml::attribute::set_element_data(deep::xml::detail::element_data &e_data, deep::xml::namespace_id *ns)
{
    this->impl_->fallback_namespace_ = deep::core::nullopt;
    this->impl_->element_data_ = &e_data;
    this->impl_->namespace_ = ns;
}
