#include "deep/cryptography/xml/signed_info.hpp"
#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN signed_info_data
{
    signed_info_data(const deep::cryptography::xml::method::canonicalization &canonicalization_method, const deep::cryptography::xml::method::signature &signature)
        : canonicalization_method_(canonicalization_method),
          signature_(signature)
    {
    }

    signed_info_data(const signed_info_data &other) = default;
    signed_info_data(signed_info_data &&other) noexcept = default;
    ~signed_info_data() = default;

    deep::cryptography::xml::method::canonicalization canonicalization_method_;
    deep::cryptography::xml::method::signature signature_;
    std::vector<deep::cryptography::xml::reference> references_;

    signed_info_data& operator=(const signed_info_data &) = default;
    signed_info_data& operator=(signed_info_data &&) noexcept = default;
};

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::signed_info::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<signed_info_data *>;

    static auto &get_storage(deep::cryptography::xml::signed_info *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::signed_info *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::signed_info::signed_info(const deep::cryptography::xml::method::canonicalization &canonicalization_method, const deep::cryptography::xml::method::signature &signature)
{
    deep::core::pimpl::construct_on(this, nullptr);
    auto &p = deep::core::pimpl::get(this);
    p = new signed_info_data(canonicalization_method, signature);
}

deep::cryptography::xml::signed_info::signed_info(const signed_info &other)
{
    deep::core::pimpl::construct_on(this, nullptr);
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new signed_info_data(*p_other.get());
    }

}

deep::cryptography::xml::signed_info::signed_info(signed_info &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::signed_info::~signed_info()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::cryptography::xml::signed_info::set_canonicalization_method(const deep::cryptography::xml::method::canonicalization &canonicalization_method)
{
    auto &p = deep::core::pimpl::get(this);
    p->canonicalization_method_ = canonicalization_method;
}

deep::cryptography::xml::method::canonicalization deep::cryptography::xml::signed_info::get_canonicalization_method() const
{
    auto &p = deep::core::pimpl::get(this);
    return p->canonicalization_method_;
}

void deep::cryptography::xml::signed_info::set_signature_method(const deep::cryptography::xml::method::signature &signature)
{
    auto &p = deep::core::pimpl::get(this);
    p->signature_ = signature;
}

deep::cryptography::xml::method::signature deep::cryptography::xml::signed_info::get_signature() const
{
    auto &p = deep::core::pimpl::get(this);
    return p->signature_;
}

void deep::cryptography::xml::signed_info::add_reference(const deep::cryptography::xml::reference &reference)
{
    auto &p = deep::core::pimpl::get(this);
    p->references_.insert(p->references_.end(), reference);
}

deep::xml::element deep::cryptography::xml::signed_info::get_element_template(deep::core::result::stack &rs) const
{
    deep::xml::element signed_info{"SignedInfo"};

    deep::xml::element canonicalization_method("CanonicalizationMethod");
    auto &p = deep::core::pimpl::get(this);
    canonicalization_method.append_attribute(deep::xml::attribute("Algorithm", p->canonicalization_method_.get_identifier()), rs);
    if(rs.has_failed())
        return signed_info;

    signed_info.append_node(canonicalization_method);

    deep::xml::element signature_method("SignatureMethod");
    signature_method.append_attribute(deep::xml::attribute("Algorithm", p->signature_.get_identifier()), rs);
    if(rs.has_failed())
        return signed_info;

    signed_info.append_node(signature_method);

    for(const auto &reference : p->references_) {
        signed_info.append_node(reference.get_element_template(rs));

        if(rs.has_failed())
            return signed_info;
    }

    return signed_info;
}

deep::cryptography::xml::signed_info& deep::cryptography::xml::signed_info::operator=(const signed_info &other)
{
    deep::cryptography::xml::signed_info(other).swap(*this);
    return *this;
}

deep::cryptography::xml::signed_info& deep::cryptography::xml::signed_info::operator=(signed_info &&other) noexcept
{
    deep::cryptography::xml::signed_info(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::signed_info::swap(deep::cryptography::xml::signed_info &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
