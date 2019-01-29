#ifndef DEEP_CRYPTOGRAPHY_XML_RESULTCATEGORY_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_RESULTCATEGORY_HPP_INCLUDED

#include "deep/cryptography/xml/config.hpp"

#include "deep/xml/element.hpp"
#include "deep/xml/attribute.hpp"

#include "deep/core/result/stack.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {

class method_result_category;
class signer_result_category;

namespace method_result_code {

using identifier_not_found_t = deep::core::result::code<deep::cryptography::xml::method_result_category, 1>;
using invalid_value_t        = deep::core::result::code<deep::cryptography::xml::method_result_category, 2>;
using empty_document_t       = deep::core::result::code<deep::cryptography::xml::method_result_category, 3>;

} /* method_result_code */

namespace signer_result_code {

using element_not_found_t            = deep::core::result::code<deep::cryptography::xml::signer_result_category, 1>;
using attribute_not_found_t          = deep::core::result::code<deep::cryptography::xml::signer_result_category, 2>;
using invalid_attribute_t            = deep::core::result::code<deep::cryptography::xml::signer_result_category, 3>;
using referenced_element_not_found_t = deep::core::result::code<deep::cryptography::xml::signer_result_category, 4>;
using no_reference_found_t           = deep::core::result::code<deep::cryptography::xml::signer_result_category, 5>;
using empty_document_t               = deep::core::result::code<deep::cryptography::xml::signer_result_category, 6>;

} /* signer_result_code */

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS method_result_category : public deep::core::result::category
{
public:
    ~method_result_category() override;

    const char *get_name() const noexcept override;
    const char *get_message(core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::cryptography::xml::method_result_code::identifier_not_found_t, const std::string &identifier) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::xml::method_result_code::invalid_value_t, const std::string &method_type, const std::string &method_value) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::xml::method_result_code::empty_document_t, const std::string &method_name) const;

    static const method_result_category &instance() noexcept;
};

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS signer_result_category : public deep::core::result::category
{
public:
    ~signer_result_category() override;

    const char *get_name() const noexcept override;
    const char *get_message(core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::element_not_found_t, const std::string &element_name) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::attribute_not_found_t, const std::string &attribute_name, const deep::xml::element &element) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::invalid_attribute_t, const deep::xml::attribute &attribute) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::referenced_element_not_found_t, const std::string &element_name) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::no_reference_found_t) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::xml::signer_result_code::empty_document_t) const;

    static const signer_result_category &instance() noexcept;
};

} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_RESULTCATEGORY_HPP_INCLUDED */
