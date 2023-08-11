#include "deep/cryptography/xml/method/canonicalization.hpp"
#include "deep/cryptography/xml/result_category.hpp"

#include "deep/core/variant.hpp"
#include "deep/core/propagate_const.hpp"

#include <algorithm>
#include <map>

namespace {

typedef deep::core::variant<deep::xml::canonicalization_parameters::version_1_0, deep::xml::canonicalization_parameters::version_1_0_exclusive, deep::xml::canonicalization_parameters::version_1_1> parameter_type;

enum class canonicalization_version : int {
    v1_0,
    v1_0_exclusive,
    v1_1
};

static const std::map<canonicalization_version, std::string> internal_map_of_canonical_method =
{
    {canonicalization_version::v1_0, "http://www.w3.org/TR/2001/REC-xml-c14n-20010315"},
    {canonicalization_version::v1_0_exclusive, "http://www.w3.org/2001/10/xml-exc-c14n#"},
    {canonicalization_version::v1_1, "http://www.w3.org/2006/12/xml-c14n11"}
};

parameter_type get_canonicalization_parameter_from_version(canonicalization_version v)
{
    switch(v) {
    case canonicalization_version::v1_0:
        return deep::xml::canonicalization_parameters::version_1_0();
    case canonicalization_version::v1_0_exclusive:
        return deep::xml::canonicalization_parameters::version_1_0_exclusive();
    case canonicalization_version::v1_1:
        return deep::xml::canonicalization_parameters::version_1_1();
    }

    deep::core::show_message_and_exit("Valor não identificado para o enum 'canonicalization_version'", 1);
    return {};
}

std::string get_identifier_from_canonicalization_parameters(const deep::xml::canonicalization_parameters::version_1_0 &)
{
    return internal_map_of_canonical_method.at(canonicalization_version::v1_0);
}

std::string get_identifier_from_canonicalization_parameters(const deep::xml::canonicalization_parameters::version_1_0_exclusive &)
{
    return internal_map_of_canonical_method.at(canonicalization_version::v1_0_exclusive);
}

std::string get_identifier_from_canonicalization_parameters(const deep::xml::canonicalization_parameters::version_1_1 &)
{
    return internal_map_of_canonical_method.at(canonicalization_version::v1_1);
}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN canonicalization_data
{
    canonicalization_data() = default;
    canonicalization_data(const parameter_type &parametros)
        : parametros_(parametros)
    {}

    canonicalization_data(const canonicalization_data &other) = default;
    canonicalization_data(canonicalization_data &&other) noexcept = default;
    ~canonicalization_data() = default;
    canonicalization_data& operator=(const canonicalization_data &other) = default;
    canonicalization_data& operator=(canonicalization_data &&other) noexcept = default;

    parameter_type parametros_;
};

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::method::canonicalization::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<canonicalization_data *>;

    static auto &get_storage(deep::cryptography::xml::method::canonicalization *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::method::canonicalization *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::method::canonicalization::canonicalization()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::xml::method::canonicalization::canonicalization(const parameter_type &method)
    : canonicalization()
{
    auto &p = deep::core::pimpl::get(this);
    p = new canonicalization_data;

    p->parametros_ = method;
}

deep::cryptography::xml::method::canonicalization::canonicalization(const cryptography::xml::method::canonicalization &other)
    : canonicalization()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new canonicalization_data(*p_other.get());
    }
}

deep::cryptography::xml::method::canonicalization::canonicalization(deep::cryptography::xml::method::canonicalization &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::method::canonicalization::~canonicalization()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

deep::cryptography::xml::method::canonicalization deep::cryptography::xml::method::canonicalization::from_identifier(const std::string &identifier, deep::core::result::stack &rs)
{
    for(const auto &it : internal_map_of_canonical_method) {
        if(it.second.compare(0, identifier.length(), identifier) == 0) {

            parameter_type t = get_canonicalization_parameter_from_version(it.first);
            std::string parameters_string = it.second.substr(identifier.length());
            deep::cryptography::xml::method::canonicalization c;

            deep::core::visit([&c, &parameters_string](const auto &const_method) {

                auto method = const_method;

                /* laço para identificação dos parâmetros */
                std::size_t start_next = 0;
                while(start_next < parameters_string.length()) {

                    std::string with_comments = "#WithComments";

                    if(parameters_string.substr(start_next, with_comments.length()) == with_comments) {
                        start_next += with_comments.size();
                        method.set_with_comments(true);
                        continue;
                    }

                    start_next++;
                }

                c = deep::cryptography::xml::method::canonicalization(method);
            }, t);

            return c;
        }
    }

    rs.assign(deep::cryptography::xml::method_result_code::identifier_not_found_t(), identifier);
    return {};
}

std::string deep::cryptography::xml::method::canonicalization::get_identifier() const
{
    std::string identifier;

    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    for(auto it : internal_map_of_canonical_method) {
       deep::core::visit([&identifier](const auto &method) {
            identifier = get_identifier_from_canonicalization_parameters(method);

            if(method.get_with_comments()) {
                if(identifier.back() != '#')
                    identifier += '#';

                identifier += "WithComments";
            }
        },  p->parametros_);
    }

    return identifier;
}

deep::core::byte_array deep::cryptography::xml::method::canonicalization::execute(const deep::core::byte_array &buffer, deep::core::result::stack &rs) const
{
    deep::core::byte_array bytes;
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    deep::core::visit([&bytes, &buffer, &rs](const auto &method) {
        bytes = deep::xml::canonicalize(buffer, method, rs);
    }, p->parametros_);

    return bytes;
}

deep::cryptography::xml::method::canonicalization &deep::cryptography::xml::method::canonicalization::operator=(const deep::cryptography::xml::method::canonicalization &other)
{
    deep::cryptography::xml::method::canonicalization(other).swap(*this);
    return *this;
}

deep::cryptography::xml::method::canonicalization &deep::cryptography::xml::method::canonicalization::operator=(deep::cryptography::xml::method::canonicalization &&other) noexcept
{
    deep::cryptography::xml::method::canonicalization(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::method::canonicalization::swap(deep::cryptography::xml::method::canonicalization &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
