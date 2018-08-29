#ifndef DEEP_XML_TEXT_HPP_INCLUDED
#define DEEP_XML_TEXT_HPP_INCLUDED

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

class DEEP_XMLLIBRARY_PUBLIC text
{
public:
    text();
    text(text &&other); /* FIXME: noexcept */
    text(const text &other);
    explicit text(const std::string &contents);
    ~text();

    std::string get_contents() const;
    void set_contents(const std::string &value);

    deep::xml::element *get_parent_element() noexcept;
    const deep::xml::element *get_parent_element() const noexcept;

    text &operator=(text &&other); /* FIXME: noexcept */
    text &operator=(const text &other);

private:
    friend deep::xml::detail::element_data;

    struct data;

    void set_element_data(deep::xml::detail::element_data &e_data) noexcept;

    deepfw::core::pimpl::container<data> impl_;
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_TEXT_HPP_INCLUDED */
