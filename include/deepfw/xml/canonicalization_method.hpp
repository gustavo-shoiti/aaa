#ifndef __DEEP_XML_CANONICAL_HPP_INCLUDED
#define __DEEP_XML_CANONICAL_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/canonicalization_parameter.hpp"

#include "deepfw/xml/document.hpp"
#include "deepfw/xml/element.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN



class DEEP_XMLLIBRARY_PUBLIC canonicalization_method
{
    DEEPFW_DECLARE_PIMPL(canonicalization_method)

public:
    enum class mode {
        c14n,
        exc_c14n,
        c14n11
    };

    explicit canonicalization_method(mode form, const canonicalization_parameter_list &parameters = {});
    canonicalization_method(const canonicalization_method &other);
    canonicalization_method(canonicalization_method &&other);
    ~canonicalization_method();

    mode get_mode() const;

    void add_parameter(const canonicalization_parameter &parameter);
    canonicalization_parameter_list get_parameter_list() const;

    deepfw::core::byte_array execute(const deepfw::core::byte_array &buffer, deepfw::core::result_status &rs) const;
    deepfw::core::byte_array execute(const deep::xml::element doc, deepfw::core::result_status &rs) const;
    deepfw::core::byte_array execute(const deep::xml::document doc, deepfw::core::result_status &rs) const;

    canonicalization_method& operator=(const canonicalization_method &other);
    canonicalization_method& operator=(canonicalization_method &&other);
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_CANONICAL_HPP_INCLUDED */
