#ifndef __DEEPFW_XML_ATTRIBUTE_HPP_INCLUDED
#define __DEEPFW_XML_ATTRIBUTE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY attribute
{
public:
    attribute(const std::string &name, const std::string &value);

    std::string get_name() const;
    void set_name(const std::string &name);

    std::string get_value() const;
    void set_value(const std::string &value);

private:
    std::string name_;
    std::string value_;
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_ATTRIBUTE_HPP_INCLUDED */
