#ifndef __DEEP_XML_NAMESPACE_ID_HPP_INCLUDED
#define __DEEP_XML_NAMESPACE_ID_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class DEEP_XMLLIBRARY_PUBLIC element;

class DEEP_XMLLIBRARY_PUBLIC namespace_id
{
    DEEPFW_DECLARE_PIMPL(namespace_id)

public:
    namespace_id(const namespace_id &other);
    namespace_id(namespace_id &&other) noexcept;
    ~namespace_id();

    void set_prefix(const std::string &prefix);
    std::string get_prefix() const;

    void set_uri(const std::string &uri);
    std::string get_uri() const;

    //const deep::xml::element * get_parent() const;

    namespace_id& operator=(const namespace_id &other);
    namespace_id& operator=(namespace_id &&other) noexcept;

private:
    friend deep::xml::element;

    namespace_id(const std::string &prefix, const std::string &uri);
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_NAMESPACE_ID_HPP_INCLUDED */
