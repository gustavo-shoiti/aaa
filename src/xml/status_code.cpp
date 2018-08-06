#include "deepfw/xml/status_code.hpp"

namespace {

class deep_xml_category_impl final : public deepfw::core::result_category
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
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}
