#include "deep/cryptography/xml/object.hpp"

#include <map>

namespace {

static const char * ATTRIBUTE_ID_NAME = "Id";
static const char * ATTRIBUTE_MIME_TYPE_NAME = "MimeType";
static const char * ATTRIBUTE_ENCODING_NAME = "Encoding";

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::object::data
{
    // key: attribute name
    // value: attribute value
    std::map<std::string, std::string> attributes_;
};

deep::cryptography::xml::object::object() = default;
deep::cryptography::xml::object::object(const object &) = default;
deep::cryptography::xml::object::object(object &&) = default;
deep::cryptography::xml::object::~object() = default;

void deep::cryptography::xml::object::set_id(const std::string &id)
{
    this->impl_->attributes_[ATTRIBUTE_ID_NAME] = id;
}

std::string deep::cryptography::xml::object::get_id() const
{
    for(const auto &it : this->impl_->attributes_) {
        if(it.first == ATTRIBUTE_ID_NAME)
            return it.second;
    }

    return {};
}

void deep::cryptography::xml::object::set_mime_type(const std::string &mime_type)
{
    this->impl_->attributes_[ATTRIBUTE_MIME_TYPE_NAME] = mime_type;
}

std::string deep::cryptography::xml::object::get_mime_type() const
{
    for(const auto &it : this->impl_->attributes_) {
        if(it.first == ATTRIBUTE_MIME_TYPE_NAME)
            return it.second;
    }

    return {};
}

void deep::cryptography::xml::object::set_encoding(const std::string &encoding)
{
    this->impl_->attributes_[ATTRIBUTE_ENCODING_NAME] = encoding;
}

std::string deep::cryptography::xml::object::get_encoding() const
{
    for(const auto &it : this->impl_->attributes_) {
        if(it.first == ATTRIBUTE_ENCODING_NAME)
            return it.second;
    }

    return {};
}

deep::xml::element deep::cryptography::xml::object::get_element_template(deep::core::result::status &rs) const
{
    deep::xml::element object{"Object"};

    for(const auto &attr : this->impl_->attributes_) {
        object.append_attribute(deep::xml::attribute{attr.first, attr.second}, rs);

        if(rs.has_failed())
            return object;
    }

    /* TODO: ainda tem elementos xml que devem ser construidos aqui, para mais informações veja a documentação da assinatura*/

    return object;
}

deep::cryptography::xml::object& deep::cryptography::xml::object::operator=(const deep::cryptography::xml::object &) = default;
deep::cryptography::xml::object& deep::cryptography::xml::object::operator=(deep::cryptography::xml::object &&) = default;
