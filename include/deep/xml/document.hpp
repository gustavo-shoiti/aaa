#ifndef DEEP_XML_DOCUMENT_HPP_INCLUDED
#define DEEP_XML_DOCUMENT_HPP_INCLUDED

#include "deep/xml/config.h"

#include "deep/core/byte_array.hpp"
#include "deep/core/result/stack.hpp"
#include "deep/core/pimpl.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class element;

class DEEPBASE_XML_VISIBILITY_CLASS document
{
public:
    struct pimpl_allocator_type;

    document();
    document(document &&other); /* TODO: noexcept */
    document(const document &other);
    ~document();

    deep::xml::element *get_root_element();
    const deep::xml::element *get_root_element() const;

    //void set_enconding(const std::string &enc);
    std::string get_enconding() const;

    deep::xml::element *append_node(deep::xml::element &&e, deep::core::result::stack &rs);
    deep::xml::element *append_node(const deep::xml::element &e, deep::core::result::stack &rs);
    //append_node(comment);
    //append_node(preprocessing_instruction);
    //append_node(document_type_definition);

    document &operator=(document &&other); /* TODO: noexcept */
    document &operator=(const document &other);

    static document load(const deep::core::byte_array &bytes, deep::core::result::stack &rs);
    static deep::core::byte_array save(const document &doc, deep::core::result::stack &rs);

    void swap(document &other) noexcept;

private:
    deep::core::pimpl::storage<document> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DOCUMENT_HPP_INCLUDED */
