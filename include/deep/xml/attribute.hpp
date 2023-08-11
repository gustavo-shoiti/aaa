#ifndef DEEP_XML_ATTRIBUTE_HPP_INCLUDED
#define DEEP_XML_ATTRIBUTE_HPP_INCLUDED

#include "deep/xml/config.h"

#include "deep/core/pimpl.hpp"
#include "deep/core/result/stack.hpp"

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
    struct pimpl_allocator_type;
    
    attribute();
    explicit attribute(const std::string &name, const std::string &value);
    explicit attribute(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns);
    attribute(const attribute &other);
    ~attribute();

    void assign(const std::string &name, const std::string &value, deep::core::result::stack &rs);
    void assign(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns, deep::core::result::stack &rs);

    void set_name(const std::string &name, deep::core::result::stack &rs);
    std::string get_name() const;

    void set_value(const std::string &value);
    std::string get_value() const;

    void set_namespace(const deep::xml::namespace_id &ns, deep::core::result::stack &rs);
    deep::xml::namespace_id *get_namespace();
    const deep::xml::namespace_id *get_namespace() const;

    deep::xml::element *get_parent_element() noexcept;
    const deep::xml::element *get_parent_element() const noexcept;

    attribute& operator=(const attribute &other);

    void swap(attribute &other) noexcept;

private:
    friend deep::xml::detail::element_data;

    void set_element_data(deep::xml::detail::element_data &e_data, deep::xml::namespace_id *ns);

    deep::core::pimpl::storage<attribute> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_ATTRIBUTE_HPP_INCLUDED */
