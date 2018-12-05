#include "deep/xml/result_category.hpp"

/*** tree_result_category ***/
deep::xml::tree_result_category::~tree_result_category()
{
}

const char *deep::xml::tree_result_category::get_name() const noexcept
{
    return "deepbase-xml-tree";
}

const char *deep::xml::tree_result_category::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::xml::tree_result_code::namespace_not_found_t::get_value():
        return "The specified namespace was not found";

    case deep::xml::tree_result_code::namespace_already_exists_t::get_value():
        return "A namespace was found with the same prefix";

    case deep::xml::tree_result_code::namespace_mismatch_t::get_value():
        return "A namespace was found with the same prefix but the URI differs";

    case deep::xml::tree_result_code::namespace_in_use_t::get_value():
        return "The namespace is being used";

    case deep::xml::tree_result_code::attribute_not_found_t::get_value():
        return "The specified attribute was not found";

    case deep::xml::tree_result_code::attribute_already_exists_t::get_value():
        return "The specified attribute already exists";

    case deep::xml::tree_result_code::root_element_already_exists_t::get_value():
        return "This document already has a root element";

    case deep::xml::tree_result_code::root_element_not_exists_t::get_value():
        return "This document does not have a root element";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::xml::tree_result_category::create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_not_found_t, const std::string &ns_prefix) const
{
    i.set_argument("namespace-prefix", ns_prefix);
}

void deep::xml::tree_result_category::create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_not_found_t, const deep::xml::namespace_id &ns) const
{
    i.set_argument("namespace-prefix", ns.get_prefix());
    i.set_argument("namespace-uri", ns.get_uri());
}

void deep::xml::tree_result_category::create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_already_exists_t, const deep::xml::namespace_id &ns) const
{
    i.set_argument("namespace-prefix", ns.get_prefix());
    i.set_argument("namespace-uri", ns.get_uri());
}

void deep::xml::tree_result_category::create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_mismatch_t, const deep::xml::namespace_id &ns, const deep::xml::namespace_id &other_ns) const
{
    i.set_argument("namespace-prefix", ns.get_prefix());
    i.set_argument("namespace-uri", ns.get_uri());
    i.set_argument("other-namespace-prefix", other_ns.get_prefix());
    i.set_argument("other-namespace-uri", other_ns.get_uri());
}

void deep::xml::tree_result_category::create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_in_use_t, const deep::xml::namespace_id &ns) const
{
    i.set_argument("namespace-prefix", ns.get_prefix());
    i.set_argument("namespace-uri", ns.get_uri());
}

void deep::xml::tree_result_category::create(deep::core::result::stack::item &i, deep::xml::tree_result_code::attribute_not_found_t, const std::string &name, const std::string &ns_prefix) const
{
    i.set_argument("attribute-name", name);
    i.set_argument("attribute-namespace-prefix", ns_prefix);
}

void deep::xml::tree_result_category::create(deep::core::result::stack::item &i, deep::xml::tree_result_code::attribute_already_exists_t, const deep::xml::attribute &attr) const
{
    i.set_argument("attribute-name", attr.get_name());
    i.set_argument("attribyute-value", attr.get_value());

    if(attr.get_namespace() != nullptr) {
        i.set_argument("attribute-namespace-prefix", attr.get_namespace()->get_prefix());
        i.set_argument("attribute-namespace-uri", attr.get_namespace()->get_uri());
    }
}

void deep::xml::tree_result_category::create(deep::core::result::stack::item &, deep::xml::tree_result_code::root_element_already_exists_t) const
{
}

void deep::xml::tree_result_category::create(deep::core::result::stack::item &, deep::xml::tree_result_code::root_element_not_exists_t) const
{
}

const deep::xml::tree_result_category &deep::xml::tree_result_category::instance()
{
    static deep::xml::tree_result_category cat;
    return cat;
}

/*** save_result_category ***/
deep::xml::save_result_category::~save_result_category()
{
}

const char *deep::xml::save_result_category::get_name() const noexcept
{
    return "deepbase-xml-save";
}

const char *deep::xml::save_result_category::get_message(core::result::severity, int value) const noexcept
{
    switch (value) {
    case deep::xml::save_result_code::invalid_codepoint_t::get_value():
        return "Invalid codepoint value";

    case deep::xml::save_result_code::invalid_utf8_character_t::get_value():
        return "Invalid UTF-8 character value";

    case deep::xml::save_result_code::invalid_utf8_sequence_t::get_value():
        return "Invalid UTF-8 sequence";

    case deep::xml::save_result_code::bad_alloc_t::get_value():
        return "Bad buffer allocation";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::xml::save_result_category::create(deep::core::result::stack::item &i, deep::xml::save_result_code::invalid_codepoint_t, const std::string &value) const
{
    i.set_argument("codepoint_value", value);
}

void deep::xml::save_result_category::create(deep::core::result::stack::item &i, deep::xml::save_result_code::invalid_utf8_character_t, const std::string &value) const
{
    i.set_argument("char_value", value);
}

void deep::xml::save_result_category::create(deep::core::result::stack::item &i, deep::xml::save_result_code::invalid_utf8_sequence_t, const std::string &remaining_size, const std::string &continuation_size) const
{
    i.set_argument("remaining_size", remaining_size);
    i.set_argument("continuation_size", continuation_size);
}

void deep::xml::save_result_category::create(deep::core::result::stack::item &, deep::xml::save_result_code::bad_alloc_t) const
{
}

const deep::xml::save_result_category &deep::xml::save_result_category::instance()
{
    static deep::xml::save_result_category cat;
    return cat;
}

/*** load_result_category ***/
deep::xml::load_result_category::~load_result_category()
{
}

const char *deep::xml::load_result_category::get_name() const noexcept
{
    return "deepbase-xml-tree";
}

const char *deep::xml::load_result_category::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::xml::load_result_code::read_error_t::get_value():
        return "The XML could not be read";

    case deep::xml::load_result_code::unexpected_node_type_t::get_value():
        return "The node type found differs from the expected";

    case deep::xml::load_result_code::unknown_node_type_t::get_value():
        return "The node type found is not recognized by the current implementation";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::xml::load_result_category::create(deep::core::result::stack::item &, deep::xml::load_result_code::read_error_t) const
{
}

void deep::xml::load_result_category::create(deep::core::result::stack::item &i, deep::xml::load_result_code::unknown_node_type_t, const std::string &type) const
{
    i.set_argument("node-type", type);
}

void deep::xml::load_result_category::create(deep::core::result::stack::item &i, deep::xml::load_result_code::unexpected_node_type_t, const std::string &expected_type, const std::string &type) const
{
    i.set_argument("expected-type", expected_type);
    i.set_argument("found-type", type);
}

const deep::xml::load_result_category &deep::xml::load_result_category::instance()
{
    static deep::xml::load_result_category cat;
    return cat;
}

/*** c14n_result_category ***/
deep::xml::c14n_result_category::~c14n_result_category()
{
}

const char *deep::xml::c14n_result_category::get_name() const noexcept
{
    return "deepbase-xml-c14n";
}

const char *deep::xml::c14n_result_category::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::xml::c14n_result_code::read_error_t::get_value():
        return "The XML could not be read";

    case deep::xml::c14n_result_code::root_not_found_t::get_value():
        return "The specified XML document doesn't have a root node";

    case deep::xml::c14n_result_code::unknown_error_t::get_value():
        return "Unknown error";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::xml::c14n_result_category::create(deep::core::result::stack::item &, deep::xml::c14n_result_code::read_error_t) const
{
}

void deep::xml::c14n_result_category::create(deep::core::result::stack::item &, deep::xml::c14n_result_code::root_not_found_t) const
{
}

//void deep::xml::c14n_result_category::create(deep::core::result::stack::item &, deep::xml::c14n_result_code::unknown_error_t) const
//{
//}

void deep::xml::c14n_result_category::create(deep::core::result::stack::item &i, deep::xml::c14n_result_code::unknown_error_t, const std::string &operation) const
{
    i.set_argument("libxml-operation", operation);
}

const deep::xml::c14n_result_category &deep::xml::c14n_result_category::instance()
{
    static deep::xml::c14n_result_category cat;
    return cat;
}
