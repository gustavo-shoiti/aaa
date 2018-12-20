#include "deep/cryptography/xml/reference.hpp"

#include <map>

namespace  {

static const char * ATTRIBUTE_ID_NAME = "Id";
static const char * ATTRIBUTE_URI_NAME = "URI";
static const char * ATTRIBUTE_TYPE_NAME = "Type";

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::reference::data
{
    data(const deep::cryptography::xml::method::digest &digest_method)
        : digest_method_(digest_method)
    {}

    data(const data &) = default;
    data(data &&) = default;
    ~data() = default;

    deep::cryptography::xml::method::digest digest_method_;
    std::vector<deep::cryptography::xml::method::transform> transforms_;
    std::map<std::string, std::string> attributes_;

    data& operator=(const data &) = default;
    data& operator=(data &&) = default;
};

deep::cryptography::xml::reference::reference(const deep::cryptography::xml::method::digest &digest_method)
    : impl_(deep::core::in_place_t(), digest_method)
{
}

deep::cryptography::xml::reference::reference(const reference &) = default;
deep::cryptography::xml::reference::reference(reference &&) = default;
deep::cryptography::xml::reference::~reference() = default;

void deep::cryptography::xml::reference::set_id(const std::string &id)
{
    this->impl_->attributes_[ATTRIBUTE_ID_NAME] = id;
}

std::string deep::cryptography::xml::reference::get_id() const
{
    for(const auto &it : this->impl_->attributes_) {
        if(it.first == ATTRIBUTE_ID_NAME)
            return it.second;
    }

    return {};
}

void deep::cryptography::xml::reference::set_uri(const std::string &uri)
{
    this->impl_->attributes_[ATTRIBUTE_URI_NAME] = uri;
}

std::string deep::cryptography::xml::reference::get_uri() const
{
    for(const auto &it : this->impl_->attributes_) {
        if(it.first == ATTRIBUTE_URI_NAME)
            return it.second;
    }

    return {};
}

void deep::cryptography::xml::reference::set_type(const std::string &type)
{
    this->impl_->attributes_[ATTRIBUTE_TYPE_NAME] = type;
}

std::string deep::cryptography::xml::reference::get_type() const
{
    for(const auto &it : this->impl_->attributes_) {
        if(it.first == ATTRIBUTE_TYPE_NAME)
            return it.second;
    }

    return {};
}

void deep::cryptography::xml::reference::add_transform(const deep::cryptography::xml::method::transform &method)
{
    this->impl_->transforms_.insert(this->impl_->transforms_.end(), method);
}

std::vector<deep::cryptography::xml::method::transform> deep::cryptography::xml::reference::get_transforms() const
{
    return this->impl_->transforms_;
}

void deep::cryptography::xml::reference::set_digest_method(const deep::cryptography::xml::method::digest &method)
{
    this->impl_->digest_method_ = method;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::reference::get_digest_method() const
{
    return this->impl_->digest_method_;
}

deep::xml::element deep::cryptography::xml::reference::get_element_template(deep::core::result::status &rs) const
{
    deep::xml::element reference{"Reference"};

    for(auto &attr : this->impl_->attributes_) {
        reference.append_attribute(deep::xml::attribute(attr.first, attr.second), rs);

        if(rs.has_failed())
            return reference;
    }

    deep::xml::element transforms("Transforms");

    for(auto &transform_method : this->impl_->transforms_) {
        deep::xml::element transform("Transform");
        transform.append_attribute(deep::xml::attribute{"Algorithm", transform_method.get_identifier()}, rs);

        if(rs.has_failed())
            return reference;

        transforms.append_node(transform);
    }

    deep::xml::element digest_method("DigestMethod");
    digest_method.append_attribute(deep::xml::attribute{"Algorithm", this->impl_->digest_method_.get_identifier()}, rs);

    deep::xml::element digest_value("DigestValue");

    reference.append_node(transforms);
    reference.append_node(digest_method);
    reference.append_node(digest_value);

    return reference;
}

deep::cryptography::xml::reference& deep::cryptography::xml::reference::operator=(const reference &) = default;
deep::cryptography::xml::reference& deep::cryptography::xml::reference::operator=(reference &&) = default;
