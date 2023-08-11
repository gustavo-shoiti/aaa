#include "deep/cryptography/xml/object.hpp"
#include "deep/core/propagate_const.hpp"

#include <map>

namespace {

static const char * ATTRIBUTE_ID_NAME = "Id";
static const char * ATTRIBUTE_MIME_TYPE_NAME = "MimeType";
static const char * ATTRIBUTE_ENCODING_NAME = "Encoding";

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN object_data
{
    object_data() = default;
    object_data(const object_data &) = default;
    object_data(object_data &&) noexcept = default;
    ~object_data() = default;
    // key: attribute name
    // value: attribute value
    std::map<std::string, std::string> attributes_;
};

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::object::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<object_data *>;

    static auto &get_storage(deep::cryptography::xml::object *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::object *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::object::object()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::xml::object::object(const deep::cryptography::xml::object &other)
    : object()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new object_data(*p_other.get());
    }
}

deep::cryptography::xml::object::object(deep::cryptography::xml::object &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::object::~object()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::cryptography::xml::object::set_id(const std::string &id)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new object_data;

    p->attributes_[ATTRIBUTE_ID_NAME] = id;
}

std::string deep::cryptography::xml::object::get_id() const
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

void deep::cryptography::xml::object::set_mime_type(const std::string &mime_type)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new object_data;

    p->attributes_[ATTRIBUTE_MIME_TYPE_NAME] = mime_type;
}

std::string deep::cryptography::xml::object::get_mime_type() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    for(const auto &it : p->attributes_) {
        if(it.first == ATTRIBUTE_MIME_TYPE_NAME)
            return it.second;
    }

    return {};
}

void deep::cryptography::xml::object::set_encoding(const std::string &encoding)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new object_data;

    p->attributes_[ATTRIBUTE_ENCODING_NAME] = encoding;
}

std::string deep::cryptography::xml::object::get_encoding() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    for(const auto &it : p->attributes_) {
        if(it.first == ATTRIBUTE_ENCODING_NAME)
            return it.second;
    }

    return {};
}

deep::xml::element deep::cryptography::xml::object::get_element_template(deep::core::result::stack &rs) const
{
    deep::xml::element object{"Object"};
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return deep::xml::element("");

    for(const auto &attr : p->attributes_) {
        object.append_attribute(deep::xml::attribute{attr.first, attr.second}, rs);

        if(rs.has_failed())
            return object;
    }

    /* TODO: ainda tem elementos xml que devem ser construidos aqui, para mais informações veja a documentação da assinatura*/

    return object;
}

deep::cryptography::xml::object &deep::cryptography::xml::object::operator=(const deep::cryptography::xml::object &other)
{
    deep::cryptography::xml::object(other).swap(*this);
    return *this;
}

deep::cryptography::xml::object &deep::cryptography::xml::object::operator=(deep::cryptography::xml::object &&other) noexcept
{
    deep::cryptography::xml::object(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::object::swap(deep::cryptography::xml::object &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
