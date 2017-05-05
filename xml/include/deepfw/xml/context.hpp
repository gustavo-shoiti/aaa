#ifndef __DEEPFW_XML_CONTEXT_HPP_INCLUDED
#define __DEEPFW_XML_CONTEXT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

namespace deepfw {
namespace xml {

class DEEPFW_XMLLIBRARY_PUBLIC context
{
public:
    bool initialize();
    void finalize();
    bool thread_initialize();
    void thread_finalize();

     static context &instance(); /* [C++11]: noexcept */

protected:
    context();
    ~context();
};

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_CONTEXT_HPP_INCLUDED */
