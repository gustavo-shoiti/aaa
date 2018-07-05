#ifndef __DEEP_XML_CDATA_SECTION_HPP_INCLUDED
#define __DEEP_XML_CDATA_SECTION_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class DEEP_XMLLIBRARY_PUBLIC cdata_section
{
    DEEPFW_DECLARE_PIMPL(cdata_section)

public:
    cdata_section();
    explicit cdata_section(const std::string &contents);
    cdata_section(const cdata_section &other);
    cdata_section(cdata_section &&other);
    ~cdata_section();

    void set_contents(const std::string &contents);
    std::string get_contents() const;

    cdata_section& operator=(const cdata_section &other);
    cdata_section& operator=(cdata_section &&other);
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_CDATA_SECTION_HPP_INCLUDED */
