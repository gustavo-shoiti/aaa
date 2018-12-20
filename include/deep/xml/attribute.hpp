#ifndef DEEP_XML_ATTRIBUTE_HPP_INCLUDED
#define DEEP_XML_ATTRIBUTE_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/result/status.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct element_data;

} /* detail */

class element;
class namespace_id;

class DEEPBASE_XML_VISIBILITY_CLASS attribute
{
public:
    explicit attribute(const std::string &name, const std::string &value);
    explicit attribute(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns);
    attribute(attribute &&) = delete;
    attribute(const attribute &other);
    ~attribute();

    void assign(const std::string &name, const std::string &value, deep::core::result::status &rs);
    void assign(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns, deep::core::result::status &rs);

    void set_name(const std::string &name, deep::core::result::status &rs);
    std::string get_name() const;

    void set_value(const std::string &value);
    std::string get_value() const;

    void set_namespace(const deep::xml::namespace_id &ns, deep::core::result::status &rs);
    deep::xml::namespace_id *get_namespace();
    const deep::xml::namespace_id *get_namespace() const;

    deep::xml::element *get_parent_element() noexcept;
    const deep::xml::element *get_parent_element() const noexcept;

    attribute& operator=(attribute &&) = delete;
    attribute& operator=(const attribute &other);

private:
    friend deep::xml::detail::element_data;

    struct data;

    void set_element_data(deep::xml::detail::element_data &e_data, deep::xml::namespace_id *ns);

    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_ATTRIBUTE_HPP_INCLUDED */
