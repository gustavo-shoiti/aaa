#include "deep/cryptography/xml/key_info.hpp"
#include "deep/core/propagate_const.hpp"

#include <vector>

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN key_info_data
{
    key_info_data() = default;
    key_info_data(const key_info_data &) = default;
    key_info_data(key_info_data &&) noexcept = default;
    ~key_info_data() = default;

    std::vector<deep::xml::element> elements_;
};

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::key_info::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<key_info_data *>;

    static auto &get_storage(deep::cryptography::xml::key_info *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::key_info *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::key_info::key_info()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::xml::key_info::key_info(const deep::cryptography::xml::key_info &other)
    : key_info()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new key_info_data(*p_other.get());
    }
}

deep::cryptography::xml::key_info::key_info(deep::cryptography::xml::key_info &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::key_info::~key_info()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::cryptography::xml::key_info::add_X509()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new key_info_data;

    deep::xml::element x509_data{"X509Data"};
    x509_data.append_node(deep::xml::element{"X509Certificate"});

    p->elements_.insert(p->elements_.end(), x509_data);
}

deep::xml::element deep::cryptography::xml::key_info::get_element_template(deep::core::result::stack &) const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return deep::xml::element("");

    deep::xml::element key_info{"KeyInfo"};
    for(const auto &e : p->elements_)
        key_info.append_node(e);

    return key_info;
}

deep::cryptography::xml::key_info &deep::cryptography::xml::key_info::operator=(const deep::cryptography::xml::key_info &other)
{
    deep::cryptography::xml::key_info(other).swap(*this);
    return *this;
}

deep::cryptography::xml::key_info &deep::cryptography::xml::key_info::operator=(deep::cryptography::xml::key_info &&other) noexcept
{
    deep::cryptography::xml::key_info(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::key_info::swap(deep::cryptography::xml::key_info &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
