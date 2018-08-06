#ifndef DEEP_XML_NAMESPACEID_HPP_INCLUDED
#define DEEP_XML_NAMESPACEID_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/pimpl.hpp"
#include "deepfw/core/result_status.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {

struct element_data;
struct namespace_data;

} /* detail */

class element;

class DEEP_XMLLIBRARY_PUBLIC namespace_id
{
public:
    explicit namespace_id(const std::string &prefix, const std::string &uri);
    namespace_id(namespace_id &&) = delete;
    namespace_id(const namespace_id &other);
    ~namespace_id();

    void set_prefix(const std::string &prefix, deepfw::core::result_status &rs);
    std::string get_prefix() const;

    void set_uri(const std::string &uri);
    std::string get_uri() const;

    bool is_default() const;

    deep::xml::element *get_parent_element() noexcept;
    const deep::xml::element *get_parent_element() const noexcept;

    namespace_id& operator=(namespace_id &&) = delete;
    namespace_id& operator=(const namespace_id &other);

private:
    friend deep::xml::detail::element_data;

    struct data;

    void set_element_data(deep::xml::detail::element_data &e_data);

    deepfw::core::pimpl::container<data> impl_;
};

DEEP_XMLLIBRARY_PUBLIC bool operator==(const deep::xml::namespace_id &a, const deep::xml::namespace_id &b);
DEEP_XMLLIBRARY_PUBLIC bool operator!=(const deep::xml::namespace_id &a, const deep::xml::namespace_id &b);

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_NAMESPACEID_HPP_INCLUDED */
