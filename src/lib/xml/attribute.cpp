#include "deep/xml/attribute.hpp"
#include "deep/xml/detail/attribute_data.hpp"
#include "deep/xml/detail/element_data.hpp"

#include "deep/core/optional.hpp"
#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_XML_VISIBILITY_HIDDEN attribute_data : public deep::xml::detail::attribute_data
{
    explicit attribute_data(const std::string &name, const std::string &value)
        : deep::xml::detail::attribute_data(name, value),
          element_data_(nullptr)
    {
    }

    attribute_data(attribute_data &&) noexcept = delete;
    attribute_data(const attribute_data &) = delete;
    ~attribute_data() = default;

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

    attribute_data &operator=(attribute_data &&) = delete;
    attribute_data &operator=(const attribute_data &) = delete;

    deep::xml::detail::element_data *element_data_;
    deep::core::optional<deep::xml::namespace_id> fallback_namespace_;
};

}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::attribute::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<attribute_data *>;

    static auto &get_storage(deep::xml::attribute *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::xml::attribute *i) noexcept {
        return i->impl_;
    }
};

deep::xml::attribute::attribute()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::xml::attribute::attribute(const std::string &name, const std::string &value)
    : attribute()
{
    auto &p = deep::core::pimpl::get(this);
    p = new attribute_data(name, value);
}

deep::xml::attribute::attribute(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns)
    : attribute(name, value)
{
    auto &p = deep::core::pimpl::get(this);

    p->fallback_namespace_ = ns;
}

deep::xml::attribute::attribute(const deep::xml::attribute &other)
    : attribute()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new attribute_data(p_other->name_, p_other->value_);
        p->fallback_namespace_ = p_other->get_namespace_for_fallback();
    }
}

deep::xml::attribute::~attribute()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::xml::attribute::assign(const std::string &name, const std::string &value, deep::core::result::stack &rs)
{
    this->set_name(name, rs);

    if (!rs.has_failed())
        this->set_value(value);
}

void deep::xml::attribute::assign(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);
    
    if(p->is_associated_to_an_element()) {
        p->element_data_->set_attribute_name_and_namespace(*p, name, ns, rs);

        if (!rs.has_failed()) {
            this->set_value(value);
            p->fallback_namespace_ = deep::core::nullopt;
        }
    } else {
        p->name_ = name;
        p->value_ = value;
        p->fallback_namespace_ = ns;
    }
}

void deep::xml::attribute::set_name(const std::string &name, deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);

    if(p->is_associated_to_an_element())
        p->element_data_->set_attribute_name(*p, name, rs);
    else
        p->name_ = name;
}

std::string deep::xml::attribute::get_name() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->name_;
}

void deep::xml::attribute::set_value(const std::string &value)
{
    auto &p = deep::core::pimpl::get(this);

    p->value_ = value;
}

std::string deep::xml::attribute::get_value() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->value_;
}

void deep::xml::attribute::set_namespace(const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);

    if(p->is_associated_to_an_element()) {
        p->element_data_->set_attribute_namespace(*p, ns, rs);

        if (!rs.has_failed())
            p->fallback_namespace_ = deep::core::nullopt;
    } else {
        p->fallback_namespace_ = ns;
    }
}

deep::xml::namespace_id *deep::xml::attribute::get_namespace()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->is_associated_to_an_element())
        return p->namespace_;
    else if(p->fallback_namespace_.has_value())
        return &p->fallback_namespace_.value();

    return nullptr;
}

const deep::xml::namespace_id *deep::xml::attribute::get_namespace() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->is_associated_to_an_element())
        return p->namespace_;
    else if(p->fallback_namespace_.has_value())
        return &p->fallback_namespace_.value();

    return nullptr;
}

deep::xml::element *deep::xml::attribute::get_parent_element() noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->is_associated_to_an_element())
        return p->element_data_->get_element();

    return nullptr;
}

const deep::xml::element *deep::xml::attribute::get_parent_element() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->is_associated_to_an_element())
        return p->element_data_->get_element();

    return nullptr;
}

deep::xml::attribute &deep::xml::attribute::operator=(const deep::xml::attribute &other)
{
    const deep::xml::namespace_id *other_ns = other.get_namespace();
    deep::core::result::stack rs;

    if(other_ns != nullptr)
        this->assign(other.get_name(), other.get_value(), *other_ns, rs);
    else
        this->assign(other.get_name(), other.get_value(), rs);

    if(rs.has_failed())
        deep::core::show_message_and_exit(1, "Falha no processo de atribuição de um objeto 'deep::xml::attribute': %s", rs.get_message());

    return *this;
}

void deep::xml::attribute::set_element_data(deep::xml::detail::element_data &e_data, deep::xml::namespace_id *ns)
{
    auto &p = deep::core::pimpl::get(this);
 
    p->fallback_namespace_ = deep::core::nullopt;
    p->element_data_ = &e_data;
    p->namespace_ = ns;
}
