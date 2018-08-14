#ifndef __DEEPFW_XML_WALKER_HPP_INCLUDED
#define __DEEPFW_XML_WALKER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/result_status.hpp"
#include "deepfw/core/pimpl.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class element;
class document;
class cdata_section;
class text;

class DEEP_XMLLIBRARY_PUBLIC tree_walker
{
public:
    tree_walker();
    tree_walker(const deep::xml::tree_walker &other);
    virtual ~tree_walker();

    void traverse_document(const deep::xml::document &doc, deepfw::core::result_status &rs);
    void traverse_element(const  deep::xml::element &e, deepfw::core::result_status &rs);

    virtual bool begin_visit_node(const deep::xml::element &e, deepfw::core::result_status &rs) = 0;
    virtual void end_visit_node(const deep::xml::element &e, deepfw::core::result_status &rs) = 0;
    virtual void visit_node(const deep::xml::text &t, deepfw::core::result_status &rs) = 0;
    virtual void visit_node(const deep::xml::cdata_section &cs, deepfw::core::result_status &rs) = 0;

    tree_walker &operator=(const tree_walker &other);

protected:
    std::string get_current_path() const;

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

class DEEP_XMLLIBRARY_PUBLIC mutable_tree_walker
{
public:
    mutable_tree_walker();
    mutable_tree_walker(const deep::xml::mutable_tree_walker &other);
    virtual ~mutable_tree_walker();

    void traverse_document(deep::xml::document &doc, deepfw::core::result_status &rs);
    void traverse_element(deep::xml::element &e, deepfw::core::result_status &rs);

    virtual bool begin_visit_node(deep::xml::element &e, deepfw::core::result_status &rs) = 0;
    virtual void end_visit_node(deep::xml::element &e, deepfw::core::result_status &rs) = 0;
    virtual void visit_node(deep::xml::text &t, deepfw::core::result_status &rs) = 0;
    virtual void visit_node(deep::xml::cdata_section &cs, deepfw::core::result_status &rs) = 0;

    mutable_tree_walker &operator=(const mutable_tree_walker &other);

protected:
    std::string get_current_path() const;

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};


DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */


#endif /* __DEEPFW_XML_WALKER_HPP_INCLUDED */
