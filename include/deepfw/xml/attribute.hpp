#ifndef DEEP_XML_ATTRIBUTE_HPP_INCLUDED
#define DEEP_XML_ATTRIBUTE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class namespace_id;

class DEEP_XMLLIBRARY_PUBLIC attribute
{
public:
    explicit attribute(const std::string &name, const std::string &value);
    explicit attribute(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns);
    attribute(attribute &&) = delete;
    attribute(const attribute &other);
    ~attribute();

    void set_name(const std::string &name);
    std::string get_name() const;

    void set_value(const std::string &value);
    std::string get_value() const;

    void set_namespace(const deep::xml::namespace_id &ns);
    deep::xml::namespace_id *get_namespace();
    const deep::xml::namespace_id *get_namespace() const;

    attribute& operator=(attribute &&) = delete;
    attribute& operator=(const attribute &other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_ATTRIBUTE_HPP_INCLUDED */
