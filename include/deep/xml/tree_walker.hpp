#ifndef DEEP_XML_TREEWALKER_HPP_INCLUDED
#define DEEP_XML_TREEWALKER_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include "deep/core/result/status.hpp"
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
    tree_walker();
    tree_walker(const deep::xml::tree_walker &other);
    virtual ~tree_walker();

    void traverse_document(const deep::xml::document &doc, deep::core::result::status &rs);
    void traverse_element(const  deep::xml::element &e, deep::core::result::status &rs);

    virtual bool begin_visit_node(const deep::xml::element &e, deep::core::result::status &rs) = 0;
    virtual void end_visit_node(const deep::xml::element &e, deep::core::result::status &rs) = 0;
    virtual void visit_node(const deep::xml::text &t, deep::core::result::status &rs) = 0;
    virtual void visit_node(const deep::xml::cdata_section &cs, deep::core::result::status &rs) = 0;

    tree_walker &operator=(const tree_walker &other);

protected:
    std::string get_current_path() const;

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

class DEEPBASE_XML_VISIBILITY_CLASS mutable_tree_walker
{
public:
    mutable_tree_walker();
    mutable_tree_walker(const deep::xml::mutable_tree_walker &other);
    virtual ~mutable_tree_walker();

    void traverse_document(deep::xml::document &doc, deep::core::result::status &rs);
    void traverse_element(deep::xml::element &e, deep::core::result::status &rs);

    virtual bool begin_visit_node(deep::xml::element &e, deep::core::result::status &rs) = 0;
    virtual void end_visit_node(deep::xml::element &e, deep::core::result::status &rs) = 0;
    virtual void visit_node(deep::xml::text &t, deep::core::result::status &rs) = 0;
    virtual void visit_node(deep::xml::cdata_section &cs, deep::core::result::status &rs) = 0;

    mutable_tree_walker &operator=(const mutable_tree_walker &other);

protected:
    std::string get_current_path() const;

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};


DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */


#endif /* DEEP_XML_TREEWALKER_HPP_INCLUDED */
