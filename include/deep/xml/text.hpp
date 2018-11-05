#ifndef DEEP_XML_TEXT_HPP_INCLUDED
#define DEEP_XML_TEXT_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include "deep/core/pimpl.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct element_data;

} /* detail */

class element;

class DEEPBASE_XML_VISIBILITY_CLASS text
{
public:
    text();
    text(text &&other); /* TODO: noexcept */
    text(const text &other);
    explicit text(const std::string &contents);
    ~text();

    std::string get_contents() const;
    void set_contents(const std::string &value);

    deep::xml::element *get_parent_element() noexcept;
    const deep::xml::element *get_parent_element() const noexcept;

    text &operator=(text &&other); /* TODO: noexcept */
    text &operator=(const text &other);

private:
    friend deep::xml::detail::element_data;

    struct data;

    void set_element_data(deep::xml::detail::element_data &e_data) noexcept;

    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_TEXT_HPP_INCLUDED */
