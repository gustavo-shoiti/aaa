#ifndef DEEP_XML_DETAIL_NAMESPACEDATA_HPP_INCLUDED
#define DEEP_XML_DETAIL_NAMESPACEDATA_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEP_XMLLIBRARY_PRIVATE namespace_data
{
    explicit namespace_data(const std::string &prefix, const std::string &uri)
        : prefix_(prefix),
          uri_(uri)
    {
    }

    namespace_data(namespace_data &&) = default;
    namespace_data(const namespace_data &) = default;
    ~namespace_data() = default;

    namespace_data &operator=(namespace_data &&) = default;
    namespace_data &operator=(const namespace_data &) = default;

    std::string prefix_;
    std::string uri_;
};

} /* detail */
DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DETAIL_NAMESPACEDATA_HPP_INCLUDED */
