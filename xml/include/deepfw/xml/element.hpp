#ifndef __DEEPFW_XML_ELEMENT_HPP_INCLUDED
#define __DEEPFW_XML_ELEMENT_HPP_INCLUDED

#include "deepfw/xml/node.hpp"
#include "deepfw/xml/detail/config.hpp"

#include <string>

namespace deepfw {
namespace xml {

class DEEPFW_XMLLIBRARY_PUBLIC element : public deepfw::xml::node
{
public:
    explicit element(const std::string &name);
    ~element();

    //void set_attribute(const std::string &name, const std::string &value);
};

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_ELEMENT_HPP_INCLUDED */
