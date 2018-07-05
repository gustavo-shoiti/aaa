#include "deepfw/cryptography-xml/method/digest.hpp"
#include "deepfw/cryptography-xml/result_status_code/method.hpp"

#include "deepfw/cryptography/cryptographic_hash.hpp"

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

}

struct DEEP_CRYPTOGRAPHY_XMLLIBRARY_PRIVATE deep::cryptography::xml::method::digest::data
{
    deep::cryptography::cryptographic_hash::algorithm algorithm_;
};

deep::cryptography::xml::method::digest::digest()
{
}

deep::cryptography::xml::method::digest::digest(const digest &) = default;
deep::cryptography::xml::method::digest::digest(digest &&) noexcept = default;
deep::cryptography::xml::method::digest::~digest() = default;

std::string deep::cryptography::xml::method::digest::get_identifier() const
{
    auto it = std::find_if(digest_algorithm_identifiers.begin(), digest_algorithm_identifiers.end(), [this](const std::pair<deep::cryptography::cryptographic_hash::algorithm, std::string> &digest) {
        return digest.first == this->impl_->algorithm_;
    });

    if(it != digest_algorithm_identifiers.end())
        return it->second;

    return {};
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_identifier(const std::string &identifier, deepfw::core::result_status &rs)
{
    auto it = std::find_if(digest_algorithm_identifiers.begin(), digest_algorithm_identifiers.end(), [&identifier](const std::pair<deep::cryptography::cryptographic_hash::algorithm, std::string> &digest) {
        return digest.second == identifier;
    });

    deep::cryptography::xml::method::digest d;

    if(it == digest_algorithm_identifiers.end()) {
        rs = deep::cryptography::xml::result_status_code::method::identificador_nao_encontrado;
        rs.set_argument("identificador", identifier);
        return {};
    }

    d.impl_->algorithm_ = it->first;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha1()
{
    deep::cryptography::xml::method::digest d;
    d.impl_->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha1;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha256()
{
    deep::cryptography::xml::method::digest d;
    d.impl_->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha256;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha224()
{
    deep::cryptography::xml::method::digest d;
    d.impl_->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha224;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha384()
{
    deep::cryptography::xml::method::digest d;
    d.impl_->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha384;
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha512()
{
    deep::cryptography::xml::method::digest d;
    d.impl_->algorithm_ = deep::cryptography::cryptographic_hash::algorithm::sha512;
    return d;
}

deepfw::core::byte_array deep::cryptography::xml::method::digest::execute(const deepfw::core::byte_array &input, deepfw::core::result_status &rs) const
{
    deep::cryptography::cryptographic_hash hash = deep::cryptography::cryptographic_hash::from_algorithm(this->impl_->algorithm_, rs);

    if(rs.has_failed())
        return {};

    hash.update(input);
    return hash.finish();
}

deep::cryptography::xml::method::digest& deep::cryptography::xml::method::digest::operator=(const digest &other) = default;
deep::cryptography::xml::method::digest& deep::cryptography::xml::method::digest::operator=(digest &&other) noexcept = default;
