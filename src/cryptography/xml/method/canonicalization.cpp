#include "deep/cryptography/xml/method/canonicalization.hpp"
#include "deep/cryptography/xml/result_status_code/method.hpp"

#include "deep/core/variant.hpp"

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

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::method::canonicalization::data
{
    data() = default;
    data(const parameter_type &parametros)
        : parametros_(parametros)
    {}

    data(const data &other) = default;
    data(data &&other) = default;

    data& operator=(const data &other) = default;
    data& operator=(data &&other) = default;

    parameter_type parametros_;
};

deep::cryptography::xml::method::canonicalization::canonicalization() = default;

deep::cryptography::xml::method::canonicalization::canonicalization(const deep::xml::canonicalization_parameters::version_1_0 &method)
    : impl_(deep::core::in_place_t(), method)
{
}

deep::cryptography::xml::method::canonicalization::canonicalization(const deep::xml::canonicalization_parameters::version_1_0_exclusive &method)
    : impl_(deep::core::in_place_t(), method)
{
}

deep::cryptography::xml::method::canonicalization::canonicalization(const deep::xml::canonicalization_parameters::version_1_1 &method)
    : impl_(deep::core::in_place_t(), method)
{
}

deep::cryptography::xml::method::canonicalization::canonicalization(const canonicalization &) = default;
deep::cryptography::xml::method::canonicalization::canonicalization(canonicalization &&) = default;
deep::cryptography::xml::method::canonicalization::~canonicalization() = default;

deep::cryptography::xml::method::canonicalization deep::cryptography::xml::method::canonicalization::from_identifier(const std::string &identifier, deep::core::result_status &rs)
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

    rs = deep::cryptography::xml::result_status_code::method::identificador_nao_encontrado;
    rs.set_argument("identificador", identifier);

    return {};
}

std::string deep::cryptography::xml::method::canonicalization::get_identifier() const
{
    std::string identifier;

    for(auto it : internal_map_of_canonical_method) {
       deep::core::visit([&identifier, &it](const auto &method) {
            identifier = get_identifier_from_canonicalization_parameters(method);

            if(method.get_with_comments()) {
                if(identifier.back() != '#')
                    identifier += '#';

                identifier += "WithComments";
            }
        },  this->impl_->parametros_);
    }

    return identifier;
}

deep::core::byte_array deep::cryptography::xml::method::canonicalization::execute(const deep::core::byte_array &buffer, deep::core::result_status &rs) const
{
    deep::core::byte_array bytes;
    deep::core::visit([&bytes, &buffer, &rs](const auto &method) {
        bytes = deep::xml::canonicalize(buffer, method, rs);
    }, this->impl_->parametros_);

    return bytes;
}

deep::cryptography::xml::method::canonicalization& deep::cryptography::xml::method::canonicalization::operator=(const deep::cryptography::xml::method::canonicalization &other) = default;
deep::cryptography::xml::method::canonicalization& deep::cryptography::xml::method::canonicalization::operator=(deep::cryptography::xml::method::canonicalization &&other) = default;
