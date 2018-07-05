#ifndef __DEEP_XML_DETAIL_NODE_DATA_HPP_INCLUDED
#define __DEEP_XML_DETAIL_NODE_DATA_HPP_INCLUDED

#include "deepfw/xml/node_type.hpp"

///#include "deepfw/xml/detail/attribute_data.hpp"

#include "deepfw/xml/document.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/text.hpp"
#include "deepfw/xml/cdata_section.hpp"

#include <vector>
#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEP_XMLLIBRARY_PRIVATE node_data_manager
{
    void (*copy_construct)(void * target, const void * source);
    void (*move_construct)(void * target, void * source);
    void (*destruct)(void * obj);
};

struct DEEP_XMLLIBRARY_PRIVATE node_data
{
    union node {
        char dummy_;
        deep::xml::document document_;
        deep::xml::element element_;
        deep::xml::text text_;
        deep::xml::cdata_section cdata_section_;

        node() : dummy_{} {}
        ~node() {}
    } u_;

    deep::xml::node_type type_;

    template <typename T> node_data_manager get_manager_impl() {
        node_data_manager nm;

        nm.copy_construct = [](void * target, const void * source) { new (target) T(*reinterpret_cast<const T *>(source)); };
        nm.move_construct = [](void * target, void * source) { new (target) T(std::move(*reinterpret_cast<T *>(source))); };
        nm.destruct = [](void * obj) { reinterpret_cast<T *>(obj)->~T(); };

        return nm;
    }

    node_data_manager get_manager(deep::xml::node_type type) {
        switch(type) {
        case deep::xml::node_type::document:
            return get_manager_impl<deep::xml::document>();

        case deep::xml::node_type::element:
            return get_manager_impl<deep::xml::element>();

        case deep::xml::node_type::text:
            return get_manager_impl<deep::xml::text>();

        case deep::xml::node_type::cdata_section:
            return get_manager_impl<deep::xml::cdata_section>();
        }

        return {nullptr, nullptr, nullptr};
    }

    /* Copy constructor */
    node_data(const node_data &other)
        : u_{}
    {
        this->get_manager(other.type_).copy_construct(&this->u_, &other.u_);
        this->type_ = other.type_;
    }

    node_data(const deep::xml::document &document)
        : u_{},
          type_{deep::xml::node_type::document}
    {
        new (reinterpret_cast<void*>(&u_.document_)) deep::xml::document{document};
    }

    node_data(const deep::xml::element &element)
        : u_{},
          type_{deep::xml::node_type::element}
    {
        new (reinterpret_cast<void*>(&u_.element_)) deep::xml::element{element};
    }

    node_data(const deep::xml::text &text)
        : u_{},
          type_{deep::xml::node_type::text}
    {
        new (reinterpret_cast<void*>(&u_.text_)) deep::xml::text{text};
    }

    node_data(const deep::xml::cdata_section &cdata_section)
        : u_{},
          type_{deep::xml::node_type::cdata_section}
    {
        new (reinterpret_cast<void*>(&u_.cdata_section_)) deep::xml::cdata_section{cdata_section};
    }

    /* Move constructor */
    node_data(node_data &&other) noexcept
        : u_{}
    {
        this->get_manager(other.type_).move_construct(&this->u_, &other.u_);
        this->type_ = std::move(other.type_);
    }

    node_data(deep::xml::document &&document)
        : u_{},
          type_{deep::xml::node_type::document}
    {
        this->get_manager(this->type_).move_construct(&this->u_, &document);
    }

    node_data(deep::xml::element &&element)
        : u_{},
          type_{deep::xml::node_type::element}
    {
        this->get_manager(this->type_).move_construct(&this->u_, &element);
    }

    node_data(deep::xml::text &&text)
        : u_{},
          type_{deep::xml::node_type::text}
    {
        this->get_manager(this->type_).move_construct(&this->u_, &text);
    }

    node_data(deep::xml::cdata_section &&cdata_section)
        : u_{},
          type_{deep::xml::node_type::cdata_section}
    {
        this->get_manager(this->type_).move_construct(&this->u_, &cdata_section);
    }

    ~node_data() {
        this->get_manager(this->type_).destruct(&this->u_);
    }

    node_data& operator=(const node_data &other) {
        this->get_manager(this->type_).destruct(&this->u_);
        this->get_manager(other.type_).copy_construct(&this->u_, &other.u_);
        this->type_ = other.type_;
        return *this;
    }

    node_data& operator=(node_data &&other) noexcept {
        this->get_manager(this->type_).destruct(&this->u_);
        this->get_manager(other.type_).move_construct(&this->u_, &other.u_);
        this->type_ = std::move(other.type_);
        return *this;
    }

};

} /* detail */
DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_DETAIL_NODE_DATA_HPP_INCLUDED */
