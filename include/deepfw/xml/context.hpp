#ifndef __DEEPFW_XML_CONTEXT_HPP_INCLUDED
#define __DEEPFW_XML_CONTEXT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY context
{
public:
     static context &instance(); /* [C++11]: noexcept */

protected:
    context();
    ~context();
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_CONTEXT_HPP_INCLUDED */
