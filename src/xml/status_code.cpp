#include "deepfw/xml/status_code.hpp"

namespace {

class deep_xml_category_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severity, int value) const override;
};

class deep_xml_load_category_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severity, int value) const override;
};

class deep_xml_c14n_category_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severity, int value) const override;
};

}

const deepfw::core::result_category &deep::xml::get_result_enum_category(deep::xml::status_code) noexcept
{
    static deep_xml_category_impl cat;
    return cat;
}

const deepfw::core::result_category &deep::xml::get_result_enum_category(deep::xml::load_status_code) noexcept
{
    static deep_xml_load_category_impl cat;
    return cat;
}

const deepfw::core::result_category &deep::xml::get_result_enum_category(deep::xml::c14n_status_code) noexcept
{
    static deep_xml_c14n_category_impl cat;
    return cat;
}

/*** deep_xml_category_impl ***/
const char *deep_xml_category_impl::get_name() const noexcept
{
    return "deepbase-xml";
}

std::string deep_xml_category_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deep::xml::status_code>(value)) {
    case deep::xml::status_code::namespace_not_found:
        return "The specified namespace was not found";

    case deep::xml::status_code::namespace_already_exists:
        return "A namespace was found with the same prefix";

    case deep::xml::status_code::namespace_mismatch:
        return "A namespace was found with the same prefix but the URI differs";

    case deep::xml::status_code::namespace_in_use:
        return "The namespace is being used";

    case deep::xml::status_code::attribute_not_found:
        return "The specified attribute was not found";

    case deep::xml::status_code::attribute_already_exists:
        return "The specified attribute already exists";

    case deep::xml::status_code::root_element_already_exists:
        return "This document already has a root element";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}

/*** deep_xml_load_category_impl ***/
const char *deep_xml_load_category_impl::get_name() const noexcept
{
    return "deepbase-xml_load";
}

std::string deep_xml_load_category_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deep::xml::load_status_code>(value)) {
    case deep::xml::load_status_code::read_error:
        return "The XML could not be read";

    case deep::xml::load_status_code::unexpected_node_type:
        return "The node type found differs from the expected";

    case deep::xml::load_status_code::unknown_node_type:
        return "The node type found is not recognized by the current implementation";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}

/*** deep_xml_c14n_category_impl ***/
const char *deep_xml_c14n_category_impl::get_name() const noexcept
{
    return "deepbase-xml_c14n";
}

std::string deep_xml_c14n_category_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deep::xml::c14n_status_code>(value)) {
    case deep::xml::c14n_status_code::read_error:
        return "The XML could not be read";

    case deep::xml::c14n_status_code::root_not_found:
        return "The specified XML document doesn't have a root node";

    case deep::xml::c14n_status_code::unknown_error:
        return "Unknown error";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}
