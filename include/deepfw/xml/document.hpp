#ifndef DEEP_XML_DOCUMENT_HPP_INCLUDED
#define DEEP_XML_DOCUMENT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/result_status.hpp"
#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class element;

class DEEP_XMLLIBRARY_PUBLIC document
{
public:
    document();
    document(document &&other); /* FIXME: noexcept */
    document(const document &other);
    ~document();

    deep::xml::element *get_root_element();
    const deep::xml::element *get_root_element() const;

    //void set_enconding(const std::string &enc);
    std::string get_enconding() const;

    deep::xml::element *append_node(deep::xml::element &&e, deepfw::core::result_status &rs);
    deep::xml::element *append_node(const deep::xml::element &e, deepfw::core::result_status &rs);
    //append_node(comment);
    //append_node(preprocessing_instruction);
    //append_node(document_type_definition);

    document &operator=(document &&other); /* FIXME: noexcept */
    document &operator=(const document &other);

    static document load(const deepfw::core::byte_array &bytes, deepfw::core::result_status &rs);
    static deepfw::core::byte_array save(const document &doc, deepfw::core::result_status &rs);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DOCUMENT_HPP_INCLUDED */
