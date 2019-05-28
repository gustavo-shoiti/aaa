#ifndef DEEP_XML_RESULTCATEGORY_HPP_INCLUDED
#define DEEP_XML_RESULTCATEGORY_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include "deep/xml/namespace_id.hpp"
#include "deep/xml/attribute.hpp"

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class tree_result_category;
class save_result_category;
class load_result_category;
class c14n_result_category;

namespace tree_result_code {

using namespace_not_found_t         = deep::core::result::code<deep::xml::tree_result_category, 1>;
using namespace_already_exists_t    = deep::core::result::code<deep::xml::tree_result_category, 2>;
using namespace_mismatch_t          = deep::core::result::code<deep::xml::tree_result_category, 3>;
using namespace_in_use_t            = deep::core::result::code<deep::xml::tree_result_category, 4>;
using attribute_not_found_t         = deep::core::result::code<deep::xml::tree_result_category, 5>;
using attribute_already_exists_t    = deep::core::result::code<deep::xml::tree_result_category, 6>;
using root_element_already_exists_t = deep::core::result::code<deep::xml::tree_result_category, 7>;
using root_element_not_exists_t     = deep::core::result::code<deep::xml::tree_result_category, 8>;

} /* tree_result_code */

namespace save_result_code {

using invalid_codepoint_t      = deep::core::result::code<deep::xml::save_result_category, 1>;
using invalid_utf8_character_t = deep::core::result::code<deep::xml::save_result_category, 2>;
using invalid_utf8_sequence_t  = deep::core::result::code<deep::xml::save_result_category, 3>;
using bad_alloc_t              = deep::core::result::code<deep::xml::save_result_category, 4>;

} /* save_status_code */

namespace load_result_code {

using read_error_t           = deep::core::result::code<deep::xml::load_result_category, 1>;
using unknown_node_type_t    = deep::core::result::code<deep::xml::load_result_category, 2>;
using unexpected_node_type_t = deep::core::result::code<deep::xml::load_result_category, 3>;

} /* load_result_code */

namespace c14n_result_code {

using read_error_t     = deep::core::result::code<deep::xml::c14n_result_category, 1>;
using root_not_found_t = deep::core::result::code<deep::xml::c14n_result_category, 2>;
using unknown_error_t  = deep::core::result::code<deep::xml::c14n_result_category, 3>;

} /* c14n_result_code */

class DEEPBASE_XML_VISIBILITY_CLASS tree_result_category : public deep::core::result::category
{
public:
    ~tree_result_category() override;

    const char *get_name() const noexcept override;
    const char *get_message(core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_not_found_t, const std::string &ns_prefix) const;
    void create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_not_found_t, const deep::xml::namespace_id &ns) const;
    void create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_already_exists_t, const deep::xml::namespace_id &ns) const;
    void create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_mismatch_t, const deep::xml::namespace_id &ns, const deep::xml::namespace_id &other_ns) const;
    void create(deep::core::result::stack::item &i, deep::xml::tree_result_code::namespace_in_use_t, const deep::xml::namespace_id &ns) const;
    void create(deep::core::result::stack::item &i, deep::xml::tree_result_code::attribute_not_found_t, const std::string &name, const std::string &ns_prefix) const;
    void create(deep::core::result::stack::item &i, deep::xml::tree_result_code::attribute_already_exists_t, const deep::xml::attribute &attr) const;
    void create(deep::core::result::stack::item &i, deep::xml::tree_result_code::root_element_already_exists_t) const;
    void create(deep::core::result::stack::item &i, deep::xml::tree_result_code::root_element_not_exists_t) const;

    static const tree_result_category &instance();
};

class DEEPBASE_XML_VISIBILITY_CLASS save_result_category : public deep::core::result::category
{
public:
    ~save_result_category() override;

    const char *get_name() const noexcept override;
    const char *get_message(core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::xml::save_result_code::invalid_codepoint_t, const std::string &value) const;
    void create(deep::core::result::stack::item &i, deep::xml::save_result_code::invalid_utf8_character_t, const std::string &value) const;
    void create(deep::core::result::stack::item &i, deep::xml::save_result_code::invalid_utf8_sequence_t, const std::string &remaining_size, const std::string &continuation_size) const;
    void create(deep::core::result::stack::item &i, deep::xml::save_result_code::bad_alloc_t) const;

    static const save_result_category &instance();
};

class DEEPBASE_XML_VISIBILITY_CLASS load_result_category : public deep::core::result::category
{
public:
    ~load_result_category() override;

    const char *get_name() const noexcept override;
    const char *get_message(core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::xml::load_result_code::read_error_t) const;
    void create(deep::core::result::stack::item &i, deep::xml::load_result_code::unknown_node_type_t, const std::string &type) const;
    void create(deep::core::result::stack::item &i, deep::xml::load_result_code::unexpected_node_type_t, const std::string &expected_type, const std::string &type) const;

    static const load_result_category &instance();
};

class DEEPBASE_XML_VISIBILITY_CLASS c14n_result_category : public deep::core::result::category
{
public:
    ~c14n_result_category() override;

    const char *get_name() const noexcept override;
    const char *get_message(core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::xml::c14n_result_code::read_error_t) const;
    void create(deep::core::result::stack::item &i, deep::xml::c14n_result_code::root_not_found_t) const;
    //void create(deep::core::result::stack::item &i, deep::xml::c14n_result_code::unknown_error_t) const;
    void create(deep::core::result::stack::item &i, deep::xml::c14n_result_code::unknown_error_t, const std::string &operation) const;

    static const c14n_result_category &instance();
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_RESULTCATEGORY_HPP_INCLUDED */
