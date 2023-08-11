#include "deep/cryptography/xml/reference.hpp"
#include "deep/core/propagate_const.hpp"

#include <map>

namespace {

static const char * ATTRIBUTE_ID_NAME = "Id";
static const char * ATTRIBUTE_URI_NAME = "URI";
static const char * ATTRIBUTE_TYPE_NAME = "Type";

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN reference_data
{
    reference_data(const deep::cryptography::xml::method::digest &digest_method)
        : digest_method_(digest_method)
    {}

    reference_data(const reference_data &) = default;
    reference_data(reference_data &&) noexcept = default;
    ~reference_data() = default;
    reference_data& operator=(const reference_data &) = default;
    reference_data& operator=(reference_data &&) noexcept = default;

    deep::cryptography::xml::method::digest digest_method_;
    std::vector<deep::cryptography::xml::method::transform> transforms_;
    std::map<std::string, std::string> attributes_;

};

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::reference::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<reference_data *>;

    static auto &get_storage(deep::cryptography::xml::reference *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::reference *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::reference::reference(const deep::cryptography::xml::method::digest &digest_method)
{
    deep::core::pimpl::construct_on(this, nullptr);
    auto &p = deep::core::pimpl::get(this);
    p = new reference_data(digest_method);
}

deep::cryptography::xml::reference::reference(const deep::cryptography::xml::reference &other)
{
    deep::core::pimpl::construct_on(this, nullptr);
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new reference_data(*p_other.get());
    }
}

deep::cryptography::xml::reference::reference(deep::cryptography::xml::reference &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::reference::~reference()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::cryptography::xml::reference::set_id(const std::string &id)
{
    auto &p = deep::core::pimpl::get(this);
    p->attributes_[ATTRIBUTE_ID_NAME] = id;
}

std::string deep::cryptography::xml::reference::get_id() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    for(const auto &it : p->attributes_) {
        if(it.first == ATTRIBUTE_ID_NAME)
            return it.second;
    }

    return {};
}

void deep::cryptography::xml::reference::set_uri(const std::string &uri)
{
    auto &p = deep::core::pimpl::get(this);
    p->attributes_[ATTRIBUTE_URI_NAME] = uri;
}

std::string deep::cryptography::xml::reference::get_uri() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    for(const auto &it : p->attributes_) {
        if(it.first == ATTRIBUTE_URI_NAME)
            return it.second;
    }

    return {};
}

void deep::cryptography::xml::reference::set_type(const std::string &type)
{
    auto &p = deep::core::pimpl::get(this);
    p->attributes_[ATTRIBUTE_TYPE_NAME] = type;
}

std::string deep::cryptography::xml::reference::get_type() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    for(const auto &it : p->attributes_) {
        if(it.first == ATTRIBUTE_TYPE_NAME)
            return it.second;
    }

    return {};
}

void deep::cryptography::xml::reference::add_transform(const deep::cryptography::xml::method::transform &method)
{
    auto &p = deep::core::pimpl::get(this);
    p->transforms_.insert(p->transforms_.end(), method);
}

std::vector<deep::cryptography::xml::method::transform> deep::cryptography::xml::reference::get_transforms() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->transforms_;
}

void deep::cryptography::xml::reference::set_digest_method(const deep::cryptography::xml::method::digest &method)
{
    auto &p = deep::core::pimpl::get(this);
    p->digest_method_ = method;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::reference::get_digest_method() const
{
    auto &p = deep::core::pimpl::get(this);
    return p->digest_method_;
}

deep::xml::element deep::cryptography::xml::reference::get_element_template(deep::core::result::stack &rs) const
{
    deep::xml::element reference{"Reference"};
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return deep::xml::element("");

    for(auto &attr : p->attributes_) {
        reference.append_attribute(deep::xml::attribute(attr.first, attr.second), rs);

        if(rs.has_failed())
            return reference;
    }

    deep::xml::element transforms("Transforms");

    for(auto &transform_method : p->transforms_) {
        deep::xml::element transform("Transform");
        transform.append_attribute(deep::xml::attribute{"Algorithm", transform_method.get_identifier()}, rs);

        if(rs.has_failed())
            return reference;

        transforms.append_node(transform);
    }

    deep::xml::element digest_method("DigestMethod");
    digest_method.append_attribute(deep::xml::attribute{"Algorithm", p->digest_method_.get_identifier()}, rs);

    deep::xml::element digest_value("DigestValue");

    reference.append_node(transforms);
    reference.append_node(digest_method);
    reference.append_node(digest_value);

    return reference;
}

deep::cryptography::xml::reference& deep::cryptography::xml::reference::operator=(const reference &other)
{
    deep::cryptography::xml::reference(other).swap(*this);
    return *this;
}

deep::cryptography::xml::reference& deep::cryptography::xml::reference::operator=(reference &&other) noexcept
{
    deep::cryptography::xml::reference(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::reference::swap(deep::cryptography::xml::reference &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
 