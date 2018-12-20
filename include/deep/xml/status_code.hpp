#ifndef DEEP_XML_STATUSCODE_HPP_INCLUDED
#define DEEP_XML_STATUSCODE_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include "deep/xml/namespace_id.hpp"
#include "deep/xml/attribute.hpp"

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_XML_VISIBILITY_CLASS status_code : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<status_code, 1> namespace_not_found{};
    static constexpr deep::core::result::status_code<status_code, 2> namespace_already_exists{};
    static constexpr deep::core::result::status_code<status_code, 3> namespace_mismatch{};
    static constexpr deep::core::result::status_code<status_code, 4> namespace_in_use{};
    static constexpr deep::core::result::status_code<status_code, 5> attribute_not_found{};
    static constexpr deep::core::result::status_code<status_code, 6> attribute_already_exists{};
    static constexpr deep::core::result::status_code<status_code, 7> root_element_already_exists{};
    static constexpr deep::core::result::status_code<status_code, 8> root_element_not_exists{};

    ~status_code();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_namespace_not_found(const std::string &namespace_prefix) noexcept;
    static deep::core::result::status_item create_namespace_not_found(const deep::xml::namespace_id &ns) noexcept;
    static deep::core::result::status_item create_namespace_already_exists(const deep::xml::namespace_id &ns) noexcept;
    static deep::core::result::status_item create_namespace_mismatch(const deep::xml::namespace_id &ns, const deep::xml::namespace_id &other_ns) noexcept;
    static deep::core::result::status_item create_namespace_in_use(const deep::xml::namespace_id &ns) noexcept;
    static deep::core::result::status_item create_attribute_not_found(const std::string &name, const std::string &ns_prefix) noexcept;
    static deep::core::result::status_item create_attribute_already_exists(const deep::xml::attribute &attribute) noexcept;
    static deep::core::result::status_item create_root_element_already_exists() noexcept;
    static deep::core::result::status_item create_root_element_not_exists() noexcept;

private:
    friend deep::core::result::status_item;
    static status_code &instance() noexcept;
};

class DEEPBASE_XML_VISIBILITY_CLASS load_status_code : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<load_status_code, 1> read_error{};
    static constexpr deep::core::result::status_code<load_status_code, 2> unknown_node_type{};
    static constexpr deep::core::result::status_code<load_status_code, 3> unexpected_node_type{};

    ~load_status_code();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_read_error() noexcept;
    static deep::core::result::status_item create_unknown_node_type(const std::string &node_type) noexcept;
    static deep::core::result::status_item create_unexpected_node_type(const std::string &expected_type, const std::string &type) noexcept;

private:
    friend deep::core::result::status_item;
    static load_status_code &instance() noexcept;
};

class DEEPBASE_XML_VISIBILITY_CLASS c14n_status_code : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<c14n_status_code, 1> read_error{};
    static constexpr deep::core::result::status_code<c14n_status_code, 2> root_not_found{};
    static constexpr deep::core::result::status_code<c14n_status_code, 3> unknown_error{};

    ~c14n_status_code();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_read_error() noexcept;
    static deep::core::result::status_item create_root_not_found() noexcept;
    static deep::core::result::status_item create_unknown_error() noexcept;
    static deep::core::result::status_item create_unknown_error(const std::string &operation) noexcept;

private:
    friend deep::core::result::status_item;
    static c14n_status_code &instance() noexcept;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_STATUSCODE_HPP_INCLUDED */
