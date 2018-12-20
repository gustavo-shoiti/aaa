#include "deep/xml/status_code.hpp"

#include "deep/core/show_message_and_exit.hpp"

/*** deep::xml::status_code ***/
deep::xml::status_code::~status_code()
{
}

deep::xml::status_code &deep::xml::status_code::instance() noexcept
{
    static deep::xml::status_code p;
    return p;
}

const char * deep::xml::status_code::get_name() const noexcept
{
    return "deepbase-xml";
}

const char * deep::xml::status_code::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::xml::status_code::namespace_not_found.get_value():
        return "The specified namespace was not found";
    case deep::xml::status_code::namespace_already_exists.get_value():
        return "A namespace was found with the same prefix";
    case deep::xml::status_code::namespace_mismatch.get_value():
        return "A namespace was found with the same prefix but the URI differs";
    case deep::xml::status_code::namespace_in_use.get_value():
        return "The namespace is being used";
    case deep::xml::status_code::attribute_not_found.get_value():
        return "The specified attribute was not found";
    case deep::xml::status_code::attribute_already_exists.get_value():
        return "The specified attribute already exists";
    case deep::xml::status_code::root_element_already_exists.get_value():
        return "This document already has a root element";
    case deep::xml::status_code::root_element_not_exists.get_value():
        return "This document does not have a root element";
    }

    this->item_not_found();
}

deep::core::result::category::id_value deep::xml::status_code::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::result::category::id_value>(&p);
}

deep::core::result::status_item deep::xml::status_code::create_namespace_not_found(const std::string &namespace_prefix) noexcept
{
    deep::core::result::status_item item(deep::xml::status_code::namespace_not_found);
    item.set_argument("namespace-prefix", namespace_prefix);
    return item;
}

deep::core::result::status_item deep::xml::status_code::create_namespace_not_found(const deep::xml::namespace_id &ns) noexcept
{
    deep::core::result::status_item item(deep::xml::status_code::namespace_not_found);
    item.set_argument("namespace-prefix", ns.get_prefix());
    item.set_argument("namespace-uri", ns.get_uri());
    return item;
}

deep::core::result::status_item deep::xml::status_code::create_namespace_already_exists(const deep::xml::namespace_id &ns) noexcept
{
    deep::core::result::status_item item(deep::xml::status_code::namespace_already_exists);
    item.set_argument("namespace-prefix", ns.get_prefix());
    item.set_argument("namespace-uri", ns.get_uri());
    return item;
}

deep::core::result::status_item deep::xml::status_code::create_namespace_mismatch(const deep::xml::namespace_id &ns, const deep::xml::namespace_id &other_ns) noexcept
{
    deep::core::result::status_item item(deep::xml::status_code::namespace_mismatch);
    item.set_argument("namespace-prefix", ns.get_prefix());
    item.set_argument("namespace-uri", ns.get_uri());
    item.set_argument("other-namespace-prefix", other_ns.get_prefix());
    item.set_argument("other-namespace-uri", other_ns.get_uri());
    return item;
}

deep::core::result::status_item deep::xml::status_code::create_namespace_in_use(const deep::xml::namespace_id &ns) noexcept
{
    deep::core::result::status_item item(deep::xml::status_code::namespace_in_use);
    item.set_argument("namespace-prefix", ns.get_prefix());
    item.set_argument("namespace-uri", ns.get_uri());
    return item;
}

deep::core::result::status_item deep::xml::status_code::create_attribute_not_found(const std::string &name, const std::string &ns_prefix) noexcept
{
    deep::core::result::status_item item(deep::xml::status_code::attribute_not_found);
    item.set_argument("attribute-name", name);
    item.set_argument("attribute-namespace-prefix", ns_prefix);
    return item;
}

deep::core::result::status_item deep::xml::status_code::create_attribute_already_exists(const deep::xml::attribute &attribute) noexcept
{
    deep::core::result::status_item item(deep::xml::status_code::attribute_already_exists);
    item.set_argument("attribute-name", attribute.get_name());
    item.set_argument("attribyute-value", attribute.get_value());

    if(attribute.get_namespace() != nullptr) {
        item.set_argument("attribute-namespace-prefix", attribute.get_namespace()->get_prefix());
        item.set_argument("attribute-namespace-uri", attribute.get_namespace()->get_uri());
    }

    return item;
}

deep::core::result::status_item deep::xml::status_code::create_root_element_already_exists() noexcept
{
    return deep::core::result::status_item(deep::xml::status_code::root_element_already_exists);
}

deep::core::result::status_item deep::xml::status_code::create_root_element_not_exists() noexcept
{
    return deep::core::result::status_item(deep::xml::status_code::root_element_not_exists);
}

/*** deep::xml::load_status_code ***/
deep::xml::load_status_code::~load_status_code()
{
}

deep::xml::load_status_code &deep::xml::load_status_code::instance() noexcept
{
    static deep::xml::load_status_code p;
    return p;
}

const char * deep::xml::load_status_code::get_name() const noexcept
{
    return "deepbase-xml_load";
}

const char * deep::xml::load_status_code::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::xml::load_status_code::read_error.get_value():
        return "The XML could not be read";
    case deep::xml::load_status_code::unexpected_node_type.get_value():
        return "The node type found differs from the expected";
    case deep::xml::load_status_code::unknown_node_type.get_value():
        return "The node type found is not recognized by the current implementation";
    }

    this->item_not_found();
}

deep::core::result::category::id_value deep::xml::load_status_code::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::result::category::id_value>(&p);
}

deep::core::result::status_item deep::xml::load_status_code::create_read_error() noexcept
{
    deep::core::result::status_item item(deep::xml::load_status_code::read_error);
    return item;
}

deep::core::result::status_item deep::xml::load_status_code::create_unknown_node_type(const std::string &node_type) noexcept
{
    deep::core::result::status_item item(deep::xml::load_status_code::unknown_node_type);
    item.set_argument("node-type", node_type);
    return item;
}

deep::core::result::status_item deep::xml::load_status_code::create_unexpected_node_type(const std::string &expected_type, const std::string &type) noexcept
{
    deep::core::result::status_item item(deep::xml::load_status_code::unexpected_node_type);
    item.set_argument("expected-type", expected_type);
    item.set_argument("found-type", type);
    return item;
}

/*** deep::xml::c14n_status_code ***/
deep::xml::c14n_status_code::~c14n_status_code()
{
}

deep::xml::c14n_status_code &deep::xml::c14n_status_code::instance() noexcept
{
    static deep::xml::c14n_status_code p;
    return p;
}

const char * deep::xml::c14n_status_code::get_name() const noexcept
{
    return "deepbase-xml_c14n";
}

const char * deep::xml::c14n_status_code::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::xml::c14n_status_code::read_error.get_value():
        return "The XML could not be read";

    case deep::xml::c14n_status_code::root_not_found.get_value():
        return "The specified XML document doesn't have a root node";

    case deep::xml::c14n_status_code::unknown_error.get_value():
        return "Unknown error";
    }

    this->item_not_found();
}

deep::core::result::category::id_value deep::xml::c14n_status_code::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::result::category::id_value>(&p);
}

deep::core::result::status_item deep::xml::c14n_status_code::create_read_error() noexcept
{
    return deep::core::result::status_item(deep::xml::c14n_status_code::read_error);
}

deep::core::result::status_item deep::xml::c14n_status_code::create_root_not_found() noexcept
{
    return deep::core::result::status_item(deep::xml::c14n_status_code::root_not_found);
}

deep::core::result::status_item deep::xml::c14n_status_code::create_unknown_error() noexcept
{
    return deep::core::result::status_item(deep::xml::c14n_status_code::unknown_error);
}

deep::core::result::status_item deep::xml::c14n_status_code::create_unknown_error(const std::string &operation) noexcept
{
    deep::core::result::status_item item(deep::xml::c14n_status_code::unknown_error);
    item.set_argument("libxml-operation", operation);
    return item;
}
