#include "deep/cryptography/xml/method/digest.hpp"
#include "deep/cryptography/xml/result_category.hpp"

#include "deep/cryptography/cryptographic_hash.hpp"
#include "deep/core/propagate_const.hpp"

#include <map>
#include <algorithm>

namespace {

static const std::map<deep::cryptography::cryptographic_hash::algorithm, std::string> digest_algorithm_identifiers =
{
    {deep::cryptography::cryptographic_hash::algorithm::sha1, "http://www.w3.org/2000/09/xmldsig#sha1"},
    {deep::cryptography::cryptographic_hash::algorithm::sha256, "http://www.w3.org/2001/04/xmlenc#sha256"},
    {deep::cryptography::cryptographic_hash::algorithm::sha224, "http://www.w3.org/2001/04/xmldsig-more#sha224"},
    {deep::cryptography::cryptographic_hash::algorithm::sha384, "http://www.w3.org/2001/04/xmldsig-more#sha384"},
    {deep::cryptography::cryptographic_hash::algorithm::sha512, "http://www.w3.org/2001/04/xmlenc#sha512"}
};

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN digest_data
{
    digest_data() = default;
    digest_data(const digest_data &) = default;
    digest_data(digest_data &&) noexcept = default;
    ~digest_data() = default;
    digest_data& operator=(const digest_data &other) = default;
    digest_data& operator=(digest_data &&other) noexcept = default;

    deep::cryptography::cryptographic_hash::algorithm algorithm_;
};

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::method::digest::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<digest_data *>;

    static auto &get_storage(deep::cryptography::xml::method::digest *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::method::digest *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::method::digest::digest()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::xml::method::digest::digest(const cryptography::xml::method::digest &other)
    : digest()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new digest_data(*p_other.get());
    }
}

deep::cryptography::xml::method::digest::digest(deep::cryptography::xml::method::digest &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::method::digest::~digest()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

std::string deep::cryptography::xml::method::digest::get_identifier() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    auto it = std::find_if(digest_algorithm_identifiers.begin(), digest_algorithm_identifiers.end(), [&p](const std::pair<deep::cryptography::cryptographic_hash::algorithm, std::string> &digest) {
        return digest.first == p->algorithm_;
    });

    if(it != digest_algorithm_identifiers.end())
        return it->second;

    return {};
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_identifier(const std::string &identifier, deep::core::result::stack &rs)
{
    auto it = std::find_if(digest_algorithm_identifiers.begin(), digest_algorithm_identifiers.end(), [&identifier](const std::pair<deep::cryptography::cryptographic_hash::algorithm, std::string> &digest) {
        return digest.second == identifier;
    });

    deep::cryptography::xml::method::digest d;
    auto &dp = deep::core::pimpl::get(&d);
    if (dp == nullptr)
        dp = new digest_data;

    if(it == digest_algorithm_identifiers.end()) {
        rs.assign(deep::cryptography::xml::method_result_code::identifier_not_found_t(), identifier);
        return {};
    }

    dp->algorithm_ = it->first;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha1()
{
    deep::cryptography::xml::method::digest d;
    auto &dp = deep::core::pimpl::get(&d);
    if (dp == nullptr)
        dp = new digest_data;

    dp->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha1;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha256()
{
    deep::cryptography::xml::method::digest d;
    auto &dp = deep::core::pimpl::get(&d);
    if (dp == nullptr)
        dp = new digest_data;

    dp->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha256;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha224()
{
    deep::cryptography::xml::method::digest d;
    auto &dp = deep::core::pimpl::get(&d);
    if (dp == nullptr)
        dp = new digest_data;

    dp->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha224;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha384()
{
    deep::cryptography::xml::method::digest d;
    auto &dp = deep::core::pimpl::get(&d);
    if (dp == nullptr)
        dp = new digest_data;

    dp->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha384;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha512()
{
    deep::cryptography::xml::method::digest d;
    auto &dp = deep::core::pimpl::get(&d);
    if (dp == nullptr)
        dp = new digest_data;

    dp->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha512;
    return d;
}

deep::core::byte_array deep::cryptography::xml::method::digest::execute(const deep::core::byte_array &input, deep::core::result::stack &rs) const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    deep::cryptography::cryptographic_hash hash = deep::cryptography::cryptographic_hash::from_algorithm(p->algorithm_, rs);

    if(rs.has_failed())
        return {};

    hash.update(input);
    return hash.finish(rs);
}

deep::cryptography::xml::method::digest &deep::cryptography::xml::method::digest::operator=(const deep::cryptography::xml::method::digest &other)
{
    deep::cryptography::xml::method::digest(other).swap(*this);
    return *this;
}

deep::cryptography::xml::method::digest &deep::cryptography::xml::method::digest::operator=(deep::cryptography::xml::method::digest &&other) noexcept
{
    deep::cryptography::xml::method::digest(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::method::digest::swap(deep::cryptography::xml::method::digest &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
