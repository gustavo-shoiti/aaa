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

DEEPFW_DEFINE_PIMPL(deep::cryptography::xml::method::digest, deep::cryptography::cryptographic_hash::algorithm)

deep::cryptography::xml::method::digest::digest()
{
}

deep::cryptography::xml::method::digest::digest(const digest &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::xml::method::digest::digest(digest &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::xml::method::digest::~digest()
{
    deepfw::core::pimpl::destruct_data(this);
}

std::string deep::cryptography::xml::method::digest::get_identifier() const
{
    DEEPFW_D(this);
    auto it = std::find_if(digest_algorithm_identifiers.begin(), digest_algorithm_identifiers.end(), [&d](const std::pair<deep::cryptography::cryptographic_hash::algorithm, std::string> &digest) {
        return digest.first == d;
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

    deepfw::core::pimpl::construct_data(&d, it->first);
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha1()
{
    deep::cryptography::xml::method::digest d;
    deepfw::core::pimpl::construct_data(&d, deep::cryptography::cryptographic_hash::algorithm::sha1);
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha256()
{
    deep::cryptography::xml::method::digest d;
    deepfw::core::pimpl::construct_data(&d, deep::cryptography::cryptographic_hash::algorithm::sha256);
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha224()
{
    deep::cryptography::xml::method::digest d;
    deepfw::core::pimpl::construct_data(&d, deep::cryptography::cryptographic_hash::algorithm::sha224);
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha384()
{
    deep::cryptography::xml::method::digest d;
    deepfw::core::pimpl::construct_data(&d, deep::cryptography::cryptographic_hash::algorithm::sha384);
    return d;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::method::digest::from_sha512()
{
    deep::cryptography::xml::method::digest d;
    deepfw::core::pimpl::construct_data(&d, deep::cryptography::cryptographic_hash::algorithm::sha512);
    return d;
}

deepfw::core::byte_array deep::cryptography::xml::method::digest::execute(const deepfw::core::byte_array &input, deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);

    deep::cryptography::cryptographic_hash hash = deep::cryptography::cryptographic_hash::from_algorithm(d, rs);

    if(rs.has_failed())
        return {};

    hash.update(input);
    return hash.finish();
}

deep::cryptography::xml::method::digest& deep::cryptography::xml::method::digest::operator=(const digest &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::cryptography::xml::method::digest& deep::cryptography::xml::method::digest::operator=(digest &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
