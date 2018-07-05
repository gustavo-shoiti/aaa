#ifndef __DEEP_XML_TEXT_HPP_INCLUDED
#define __DEEP_XML_TEXT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class DEEP_XMLLIBRARY_PUBLIC text
{
    DEEPFW_DECLARE_PIMPL(text)

public:
    text();
    text(const std::string &value);
    text(const text &other);
    text(text &&other) noexcept;
    ~text();

    std::string get_contents() const;
    void set_contents(const std::string &value);

    text& operator=(const text &other);
    text& operator=(text &&other) noexcept;
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_TEXT_HPP_INCLUDED */
