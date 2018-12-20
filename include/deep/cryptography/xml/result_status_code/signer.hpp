#ifndef DEEP_CRYPTOGRAPHY_XML_RESULTSTATUSCODE_SIGNER_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_RESULTSTATUSCODE_SIGNER_HPP_INCLUDED

#include "deep/cryptography/xml/config.hpp"
#include "deep/core/result/status.hpp"

#include "deep/xml/element.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace result_status_code {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS signer : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<signer, 1> element_not_found{};
    static constexpr deep::core::result::status_code<signer, 2> attribute_not_found{};
    static constexpr deep::core::result::status_code<signer, 3> invalid_attribute{};
    static constexpr deep::core::result::status_code<signer, 4> referenced_element_not_found{};
    static constexpr deep::core::result::status_code<signer, 5> no_reference_found{};
    static constexpr deep::core::result::status_code<signer, 6> empty_document{};

    ~signer();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_element_not_found(const std::string &element_name) noexcept;
    static deep::core::result::status_item create_attribute_not_found(const std::string &attribute_name, const deep::xml::element &element) noexcept;
    static deep::core::result::status_item create_invalid_attribute(const deep::xml::attribute &attribute) noexcept;
    static deep::core::result::status_item create_referenced_element_not_found(const std::string &element_name) noexcept;
    static deep::core::result::status_item create_no_reference_found() noexcept;
    static deep::core::result::status_item create_empty_document() noexcept;

private:
    friend deep::core::result::status_item;
    static signer &instance() noexcept;
};

} /* result_status_code */
} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_RESULTSTATUSCODE_SIGNER_HPP_INCLUDED */
