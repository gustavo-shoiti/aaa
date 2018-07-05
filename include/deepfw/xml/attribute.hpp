#ifndef __DEEP_XML_ATTRIBUTE_HPP_INCLUDED
#define __DEEP_XML_ATTRIBUTE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"

#include "deepfw/xml/namespace_list.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class DEEP_XMLLIBRARY_PUBLIC attribute
{
    DEEPFW_DECLARE_PIMPL(attribute)

public:
    explicit attribute(const std::string &name, const std::string &value);
    attribute(const attribute &other);
    attribute(attribute &&other) noexcept;
    ~attribute();

    void set_associated_namespace(const deep::xml::namespace_id * namespace_id);
    void set_associated_namespace(const deep::xml::namespace_list::const_iterator &namespace_id);
    void set_associated_namespace(const std::string &prefix = std::string{});
    const namespace_id * get_associated_namespace() const;

    bool is_id() const;

    void set_name(const std::string &name);
    std::string get_name() const;

    void set_value(const std::string &value);
    std::string get_value() const;

    //const deep::xml::element * get_parent() const;

    attribute& operator=(const attribute &other);
    attribute& operator=(attribute &&other) noexcept;

private:
    friend deep::xml::element;

    attribute(attribute &&other, const deep::xml::element * parent);
    attribute(const attribute &other, const deep::xml::element * parent);
    attribute(const deep::xml::element * parent, const std::string &name, const std::string &value);
    attribute(const deep::xml::element * paent, const std::string &name, const std::string &value, deep::xml::namespace_list::const_iterator namespace_id);

    //void set_parent(deep::xml::element * parent);
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_ATTRIBUTE_HPP_INCLUDED */
