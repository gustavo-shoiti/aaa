#ifndef DEEP_XML_DOCUMENT_HPP_INCLUDED
#define DEEP_XML_DOCUMENT_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include "deep/core/byte_array.hpp"
#include "deep/core/result/status.hpp"
#include "deep/core/pimpl.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class element;

class DEEPBASE_XML_VISIBILITY_CLASS document
{
public:
    document();
    document(document &&other); /* TODO: noexcept */
    document(const document &other);
    ~document();

    deep::xml::element *get_root_element();
    const deep::xml::element *get_root_element() const;

    //void set_enconding(const std::string &enc);
    std::string get_enconding() const;

    deep::xml::element *append_node(deep::xml::element &&e, deep::core::result::status &rs);
    deep::xml::element *append_node(const deep::xml::element &e, deep::core::result::status &rs);
    //append_node(comment);
    //append_node(preprocessing_instruction);
    //append_node(document_type_definition);

    document &operator=(document &&other); /* TODO: noexcept */
    document &operator=(const document &other);

    static document load(const deep::core::byte_array &bytes, deep::core::result::status &rs);
    static deep::core::byte_array save(const document &doc, deep::core::result::status &rs);

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DOCUMENT_HPP_INCLUDED */
