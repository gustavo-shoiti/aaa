#include "deepfw/xml/detail/save_xml.hpp"

#include "deepfw/xml/element.hpp"
#include "deepfw/xml/range.hpp"
#include "deepfw/xml/node_cast.hpp"

#include "deepfw/xml/result_status_code/process.hpp"

#include "deepfw/core/utility.hpp"

namespace {

deepfw::core::byte_array save_node(const deep::xml::node &node, deepfw::core::result_status &rs);

std::string get_identifier_of_element(const deep::xml::element &element)
{
    if(element.get_associated_namespace() != nullptr && !element.get_associated_namespace()->get_prefix().empty())
        return element.get_associated_namespace()->get_prefix() + ":" + element.get_name();
    else
        return element.get_name();
}

deepfw::core::byte_array start_element(const deep::xml::element &element)
{
    std::string identifier = "<" + get_identifier_of_element(element);

    for(auto &n : deep::xml::namespace_range(element)) {
        identifier += " xmlns";

        if(!n.get_prefix().empty())
            identifier += ":" + n.get_prefix();

        identifier += "=\"" + n.get_uri() + "\"";
    }

    for(auto &attr : deep::xml::attr_range(element)) {
        identifier += " ";

        if(attr.get_associated_namespace() != nullptr && !attr.get_associated_namespace()->get_prefix().empty())
            identifier += attr.get_associated_namespace()->get_prefix() + ":";

        identifier += attr.get_name() + "=\"" + attr.get_value() + "\"";
    }

    if(element.get_nodes().empty())
        identifier += "/";

    identifier += ">";
    return deepfw::core::byte_array{identifier.begin(), identifier.end()};
}

deepfw::core::byte_array end_element(const deep::xml::element &element)
{
    if(element.get_nodes().empty())
        return {};

    std::string identifier = "</" + get_identifier_of_element(element) + ">";
    return deepfw::core::byte_array{identifier.begin(), identifier.end()};
}

deepfw::core::byte_array save_element(const deep::xml::element &element, deepfw::core::result_status &rs)
{
    deepfw::core::byte_array bytes = start_element(element);

    for(auto &n : deep::xml::node_range(element)) {
        auto bytes_of_child = save_node(*n, rs);

        if(rs.has_failed())
            return {};

        bytes.insert(bytes.end(), bytes_of_child.begin(), bytes_of_child.end());
    }

    auto final_of_element = end_element(element);
    bytes.insert(bytes.end(), final_of_element.begin(), final_of_element.end());

    return bytes;
}

template <typename T>
typename std::enable_if<std::is_same<typename std::decay<T>::type, deep::xml::text>::value ||
                        std::is_same<typename std::decay<T>::type, deep::xml::cdata_section>::value, deepfw::core::byte_array>::type
save_contents(const T &value)
{
    std::string contents = value.get_contents();
    return deepfw::core::byte_array{contents.begin(), contents.end()};
}

deepfw::core::byte_array save_node(const deep::xml::node &node, deepfw::core::result_status &rs)
{
    switch(node.get_type()) {
    case deep::xml::node_type::document:
        rs = deep::xml::result_status_code::process::erro_ao_escrever_xml;
        rs.set_argument("Tipo de node inválido", "document");
        return {};

    case deep::xml::node_type::element:
        return save_element(deep::xml::node_cast<const deep::xml::element&>(node), rs);

    case deep::xml::node_type::text:
        return save_contents(deep::xml::node_cast<const deep::xml::text&>(node));

    case deep::xml::node_type::cdata_section:
        return save_contents(deep::xml::node_cast<const deep::xml::cdata_section&>(node));
    }

    rs = deep::xml::result_status_code::process::erro_ao_escrever_xml;
    rs.set_argument("Tipo de node inválido", "não identificado");
    return {};
}

}

deepfw::core::byte_array deep::xml::detail::save_xml(const deep::xml::document &document, deepfw::core::result_status &rs)
{
    deepfw::core::byte_array bytes;

    for(auto &n : deep::xml::node_range(document)) {
        auto bytes_of_child = save_node(*n, rs);

        if(rs.has_failed())
            return {};

        bytes.insert(bytes.end(), bytes_of_child.begin(), bytes_of_child.end());
    }

    return bytes;
}
