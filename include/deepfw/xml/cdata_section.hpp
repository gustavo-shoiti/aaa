#ifndef DEEP_XML_CDATASECTION_HPP_INCLUDED
#define DEEP_XML_CDATASECTION_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {

struct element_data;

} /* detail */

class element;

class DEEP_XMLLIBRARY_PUBLIC cdata_section
{
public:
    cdata_section();
    cdata_section(cdata_section &&other); /* FIXME: noexcept */
    cdata_section(const cdata_section &other);
    explicit cdata_section(const std::string &contents);
    ~cdata_section();

    std::string get_contents() const;
    void set_contents(const std::string &value);

    deep::xml::element *get_parent_element() noexcept;
    const deep::xml::element *get_parent_element() const noexcept;

    cdata_section &operator=(cdata_section &&other); /* FIXME: noexcept */
    cdata_section &operator=(const cdata_section &other);

private:
    friend deep::xml::detail::element_data;

    struct data;

    void set_element_data(deep::xml::detail::element_data &e_data) noexcept;

    deepfw::core::pimpl::container<data> impl_;
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_CDATASECTION_HPP_INCLUDED */
