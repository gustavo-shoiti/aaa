#ifndef DEEP_XML_TREEWALKER_HPP_INCLUDED
#define DEEP_XML_TREEWALKER_HPP_INCLUDED

#include "deep/xml/config.h"

#include "deep/core/result/stack.hpp"
#include "deep/core/pimpl.hpp"

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class element;
class document;
class cdata_section;
class text;

class DEEPBASE_XML_VISIBILITY_CLASS tree_walker
{
public:
    struct pimpl_allocator_type;

    tree_walker();
    tree_walker(const deep::xml::tree_walker &other);
    virtual ~tree_walker();

    void traverse_document(const deep::xml::document &doc, deep::core::result::stack &rs);
    void traverse_element(const  deep::xml::element &e, deep::core::result::stack &rs);

    virtual bool begin_visit_node(const deep::xml::element &e, deep::core::result::stack &rs) = 0;
    virtual void end_visit_node(const deep::xml::element &e, deep::core::result::stack &rs) = 0;
    virtual void visit_node(const deep::xml::text &t, deep::core::result::stack &rs) = 0;
    virtual void visit_node(const deep::xml::cdata_section &cs, deep::core::result::stack &rs) = 0;

    virtual tree_walker &operator=(const tree_walker &other) = 0;

    void swap(tree_walker &other) noexcept;

protected:
    std::string get_current_path() const;

private:
    deep::core::pimpl::storage<tree_walker> impl_;
};

class DEEPBASE_XML_VISIBILITY_CLASS mutable_tree_walker
{
public:
    struct pimpl_allocator_type;

    mutable_tree_walker();
    mutable_tree_walker(const deep::xml::mutable_tree_walker &other);
    virtual ~mutable_tree_walker();

    void traverse_document(deep::xml::document &doc, deep::core::result::stack &rs);
    void traverse_element(deep::xml::element &e, deep::core::result::stack &rs);

    virtual bool begin_visit_node(deep::xml::element &e, deep::core::result::stack &rs) = 0;
    virtual void end_visit_node(deep::xml::element &e, deep::core::result::stack &rs) = 0;
    virtual void visit_node(deep::xml::text &t, deep::core::result::stack &rs) = 0;
    virtual void visit_node(deep::xml::cdata_section &cs, deep::core::result::stack &rs) = 0;

    virtual mutable_tree_walker &operator=(const mutable_tree_walker &other) = 0;

    void swap(mutable_tree_walker &other) noexcept;

protected:
    std::string get_current_path() const;

private:
    deep::core::pimpl::storage<mutable_tree_walker> impl_;
};


DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_TREEWALKER_HPP_INCLUDED */
