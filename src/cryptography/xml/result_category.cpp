#include "deep/cryptography/xml/result_category.hpp"

/*** method ***/
deep::cryptography::xml::method_result_category::~method_result_category()
{
}

const char *deep::cryptography::xml::method_result_category::get_name() const noexcept
{
    return "deepbase-cryptography-xml-method";
}

const char *deep::cryptography::xml::method_result_category::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::cryptography::xml::method_result_code::identifier_not_found_t::get_value():
        return "The requested identifier could not be found";

    case deep::cryptography::xml::method_result_code::invalid_value_t::get_value():
        return "The requested method was not found";

    case deep::cryptography::xml::method_result_code::empty_document_t::get_value():
        return "Empty document";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::cryptography::xml::method_result_category::create(deep::core::result::stack::item &i, deep::cryptography::xml::method_result_code::identifier_not_found_t, const std::string &identifier) const
{
    i.set_argument("identifier", identifier);
}

void deep::cryptography::xml::method_result_category::create(deep::core::result::stack::item &i, deep::cryptography::xml::method_result_code::invalid_value_t, const std::string &method_type, const std::string &method_value) const
{
    i.set_argument("method-type", method_type);
    i.set_argument("method-value", method_value);
}

void deep::cryptography::xml::method_result_category::create(deep::core::result::stack::item &i, deep::cryptography::xml::method_result_code::empty_document_t, const std::string &method_name) const
{
    i.set_argument("method-name", method_name);
}

const deep::cryptography::xml::method_result_category &deep::cryptography::xml::method_result_category::instance() noexcept
{
    static deep::cryptography::xml::method_result_category cat;
    return cat;
}

/*** signer ***/
deep::cryptography::xml::signer_result_category::~signer_result_category()
{
}

const char *deep::cryptography::xml::signer_result_category::get_name() const noexcept
{
    return "deepbase-cryptography-xml-signer";
}

const char *deep::cryptography::xml::signer_result_category::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::cryptography::xml::signer_result_code::element_not_found_t::get_value():
        return "The XML element was not found";

    case deep::cryptography::xml::signer_result_code::attribute_not_found_t::get_value():
        return "The XML attribute was not found";

    case deep::cryptography::xml::signer_result_code::invalid_attribute_t::get_value():
        return "Invalid attribute value";

    case deep::cryptography::xml::signer_result_code::referenced_element_not_found_t::get_value():
        return "The signature reference element was not found";

    case deep::cryptography::xml::signer_result_code::no_reference_found_t::get_value():
        return "No reference is set";

    case deep::cryptography::xml::signer_result_code::empty_document_t::get_value():
        return "Empty document";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::cryptography::xml::signer_result_category::create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::element_not_found_t, const std::string &element_name) const
{
    i.set_argument("element-name", element_name);
}

void deep::cryptography::xml::signer_result_category::create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::attribute_not_found_t, const std::string &attribute_name, const deep::xml::element &element) const
{
    i.set_argument("attribute-name", attribute_name);
    i.set_argument("element-name", element.get_name());
}

void deep::cryptography::xml::signer_result_category::create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::invalid_attribute_t, const deep::xml::attribute &attribute) const
{
    i.set_argument("attribute-name", attribute.get_name());
    i.set_argument("attribute-value", attribute.get_value());
}

void deep::cryptography::xml::signer_result_category::create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::referenced_element_not_found_t, const std::string &element_name) const
{
    i.set_argument("element-name", element_name);
}

void deep::cryptography::xml::signer_result_category::create(deep::core::result::stack::item &, deep::cryptography::xml::signer_result_code::no_reference_found_t) const
{
}

void deep::cryptography::xml::signer_result_category::create(deep::core::result::stack::item &, deep::cryptography::xml::signer_result_code::empty_document_t) const
{
}

const deep::cryptography::xml::signer_result_category &deep::cryptography::xml::signer_result_category::instance() noexcept
{
    static deep::cryptography::xml::signer_result_category cat;
    return cat;
}
