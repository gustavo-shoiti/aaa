#include "deep/cryptography/xml/signature_template.hpp"
#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN signature_template_data
{
    signature_template_data(const deep::cryptography::xml::signed_info &signed_info,
         const deep::core::optional<deep::cryptography::xml::key_info> &key_info,
         const std::vector<deep::cryptography::xml::object> &objects)
        : signed_info_(signed_info),
          key_info_(key_info),
          objects_(objects)
    {
    }

    deep::cryptography::xml::signed_info signed_info_;
    deep::core::optional<deep::cryptography::xml::key_info> key_info_;
    std::vector<deep::cryptography::xml::object> objects_;
};

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::signature_template::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<signature_template_data *>;

    static auto &get_storage(deep::cryptography::xml::signature_template *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::signature_template *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::signature_template::signature_template(const deep::cryptography::xml::signed_info &signed_info,
                                                                const deep::core::optional<deep::cryptography::xml::key_info> &key_info,
                                                                const std::vector<deep::cryptography::xml::object> &objects)
{
    deep::core::pimpl::construct_on(this, nullptr);
    auto &p = deep::core::pimpl::get(this);
    p = new signature_template_data(signed_info, key_info, objects);
}

deep::cryptography::xml::signature_template::signature_template(const deep::cryptography::xml::signature_template &other)
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new signature_template_data(*p_other.get());
    }
}

deep::cryptography::xml::signature_template::signature_template(deep::cryptography::xml::signature_template &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::signature_template::~signature_template()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::cryptography::xml::signature_template::set_signed_info(const deep::cryptography::xml::signed_info &signed_info)
{
    auto &p = deep::core::pimpl::get(this);
    p->signed_info_ = signed_info;
}

deep::cryptography::xml::signed_info deep::cryptography::xml::signature_template::get_signed_info() const
{
    auto &p = deep::core::pimpl::get(this);
    return p->signed_info_;
}

void deep::cryptography::xml::signature_template::set_key_info(const deep::core::optional<deep::cryptography::xml::key_info> &key_info)
{
    auto &p = deep::core::pimpl::get(this);
    p->key_info_ = key_info;
}

deep::core::optional<deep::cryptography::xml::key_info> deep::cryptography::xml::signature_template::get_key_info() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->key_info_;
}

//void deep::cryptography::xml::signature_template::append_object()
//{
//    /* TODO */
//}

deep::xml::element deep::cryptography::xml::signature_template::get_element_template(deep::core::result::stack &rs) const
{
    deep::xml::element signature{"Signature"};
    signature.append_namespace(deep::xml::namespace_id(std::string(), "http://www.w3.org/2000/09/xmldsig#"), rs);
    if(rs.has_failed())
        return signature;

    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return signature;

    signature.append_node(p->signed_info_.get_element_template(rs));
    if(rs.has_failed())
        return signature;

    signature.append_node(deep::xml::element{"SignatureValue"});

    if(p->key_info_.has_value()) {
        signature.append_node(p->key_info_->get_element_template(rs));
        if(rs.has_failed())
            return signature;
    }

    /* TODO: append objects */

    return signature;
}

deep::cryptography::xml::signature_template& deep::cryptography::xml::signature_template::operator=(const deep::cryptography::xml::signature_template &other)
{
    deep::cryptography::xml::signature_template(other).swap(*this);
    return *this;
}

deep::cryptography::xml::signature_template& deep::cryptography::xml::signature_template::operator=(deep::cryptography::xml::signature_template &&other) noexcept
{
    deep::cryptography::xml::signature_template(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::signature_template::swap(deep::cryptography::xml::signature_template &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
