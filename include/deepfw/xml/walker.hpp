#ifndef __DEEPFW_XML_WALKER_HPP_INCLUDED
#define __DEEPFW_XML_WALKER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/element.hpp"

#include "deepfw/core/result_status.hpp"
#include "deepfw/core/pimpl.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY walker
{
    DEEPFW_DECLARE_PIMPL(walker)

public:
    walker();
    walker(const deepfw::xml::walker &other);
    virtual ~walker();

    void traverse_document(const deepfw::xml::document &doc, deepfw::core::result_status &rs);
    void traverse_element(const  deepfw::xml::element &e, deepfw::core::result_status &rs);

    virtual bool begin_visit_node(const deepfw::xml::element &e, deepfw::core::result_status &rs) = 0;
    virtual void end_visit_node(const deepfw::xml::element &e, deepfw::core::result_status &rs) = 0;
    virtual void visit_node(const deepfw::xml::text &t, deepfw::core::result_status &rs) = 0;
    virtual void visit_node(const deepfw::xml::cdata_section &cs, deepfw::core::result_status &rs) = 0;

    walker &operator=(const walker &other);

protected:
    std::string get_current_path() const;
};

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY mutable_walker
{
    DEEPFW_DECLARE_PIMPL(mutable_walker)

public:
    mutable_walker();
    mutable_walker(const deepfw::xml::mutable_walker &other);
    virtual ~mutable_walker();

    void traverse_document(deepfw::xml::document &doc, deepfw::core::result_status &rs);
    void traverse_element(deepfw::xml::element &e, deepfw::core::result_status &rs);

    virtual bool begin_visit_node(deepfw::xml::element &e, deepfw::core::result_status &rs) = 0;
    virtual void end_visit_node(deepfw::xml::element &e, deepfw::core::result_status &rs) = 0;
    virtual void visit_node(deepfw::xml::text &t, deepfw::core::result_status &rs) = 0;
    virtual void visit_node(deepfw::xml::cdata_section &cs, deepfw::core::result_status &rs) = 0;

    mutable_walker &operator=(const mutable_walker &other);

protected:
    std::string get_current_path() const;
};


} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */


#endif /* __DEEPFW_XML_WALKER_HPP_INCLUDED */
