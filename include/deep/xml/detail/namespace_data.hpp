#ifndef DEEP_XML_DETAIL_NAMESPACEDATA_HPP_INCLUDED
#define DEEP_XML_DETAIL_NAMESPACEDATA_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_XML_VISIBILITY_HIDDEN namespace_data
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
DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DETAIL_NAMESPACEDATA_HPP_INCLUDED */
