#include "deepfw/cryptography-xml/method/canonicalization.hpp"
#include "deepfw/cryptography-xml/result_status_code/method.hpp"

#include <algorithm>

namespace {

static const std::map<deep::xml::canonicalization_method::mode, std::string> internal_map_of_canonical_method =
{
    {deep::xml::canonicalization_method::mode::c14n, "http://www.w3.org/TR/2001/REC-xml-c14n-20010315"},
    {deep::xml::canonicalization_method::mode::exc_c14n, "http://www.w3.org/2001/10/xml-exc-c14n#"},
    {deep::xml::canonicalization_method::mode::c14n11, "http://www.w3.org/2006/12/xml-c14n11"}
};

deep::xml::canonicalization_parameter_list get_canonicalization_parameters(const std::string &identifier_parameters)
{
    deep::xml::canonicalization_parameter_list list;

    std::size_t start_next = 0;
    while(start_next < identifier_parameters.length()) {

        std::string with_comments = "#WithComments";

        if(identifier_parameters.substr(start_next, with_comments.length()) == with_comments) {
            start_next += with_comments.size();
            continue;
        }
    }

    return list;
}

}

DEEPFW_DEFINE_PIMPL(deep::cryptography::xml::method::canonicalization, deep::xml::canonicalization_method)

deep::cryptography::xml::method::canonicalization::canonicalization()
{
}

deep::cryptography::xml::method::canonicalization::canonicalization(const deep::xml::canonicalization_method &method)
{
    deepfw::core::pimpl::construct_data(this, method);
}

deep::cryptography::xml::method::canonicalization::canonicalization(const canonicalization &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::xml::method::canonicalization::canonicalization(canonicalization &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::xml::method::canonicalization::~canonicalization()
{
    deepfw::core::pimpl::destruct_data(this);
}

deep::cryptography::xml::method::canonicalization deep::cryptography::xml::method::canonicalization::from_identifier(const std::string &identifier, deepfw::core::result_status &rs)
{
    deep::xml::canonicalization_method::mode mode;
    std::string parameters_string;

    for(const auto &it : internal_map_of_canonical_method) {
        if(it.second.compare(0, identifier.length(), identifier) == 0) {
            mode = it.first;
            parameters_string = it.second.substr(identifier.length());

            if(!parameters_string.empty() && parameters_string.front() != '#')
                parameters_string.insert(parameters_string.begin(), '#');

            return deep::cryptography::xml::method::canonicalization{deep::xml::canonicalization_method{mode, get_canonicalization_parameters(parameters_string)}};
        }
    }

    rs = deep::cryptography::xml::result_status_code::method::identificador_nao_encontrado;
    rs.set_argument("identificador", identifier);
    return {};
}

std::string deep::cryptography::xml::method::canonicalization::get_identifier() const
{
    DEEPFW_D(this);

    std::string identifier;

    auto it = std::find_if(internal_map_of_canonical_method.begin(), internal_map_of_canonical_method.end(), [&d](const auto &pair) {
        return pair.first == d.get_mode();
    });

    if(it == internal_map_of_canonical_method.end())
        return {};

    identifier = it->second;

    for(auto &parameter : d.get_parameter_list()) {
        if(identifier.back() != '#')
            identifier += '#';

        switch(parameter.get_type()) {
        case deep::xml::canonicalization_parameter::type::with_comments:
            identifier += "WithComments";
        }
    }

    return identifier;
}

deepfw::core::byte_array deep::cryptography::xml::method::canonicalization::execute(const deepfw::core::byte_array &buffer, deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);
    return d.execute(buffer, rs);
}

deep::cryptography::xml::method::canonicalization& deep::cryptography::xml::method::canonicalization::operator=(const deep::cryptography::xml::method::canonicalization &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::cryptography::xml::method::canonicalization& deep::cryptography::xml::method::canonicalization::operator=(deep::cryptography::xml::method::canonicalization &&other)
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
