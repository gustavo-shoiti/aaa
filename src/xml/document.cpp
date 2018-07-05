#include "deepfw/xml/document.hpp"

#include "deepfw/xml/element.hpp"
#include "deepfw/xml/node_cast.hpp"
#include "deepfw/xml/range.hpp"

#include "deepfw/xml/detail/load_xml.hpp"
#include "deepfw/xml/detail/save_xml.hpp"

#include <algorithm>

namespace {

struct document_data {
    deep::xml::node_list nodes_;
    mutable deep::xml::element * root_element_;
};

}

DEEPFW_DEFINE_PIMPL(deep::xml::document, document_data)

deep::xml::document::document()
{
    deepfw::core::pimpl::construct_data(this);
}

deep::xml::document::document(const document &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::xml::document::document(document &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::xml::document::~document()
{
    for(auto &n : deep::xml::node_range(*this))
        delete n;

    deepfw::core::pimpl::destruct_data(this);
}

///void deep::xml::document::append_child(const deep::xml::element &root)
///{
///    DEEPFW_D(this);
///
///    if(d.root_element_ == nullptr) {
///        auto n = new deep::xml::node{root};
///        d.root_element_ = deep::xml::node_cast<deep::xml::element *>(n);
///        d.nodes_.push_back(n);
///
///    } else {
///        delete d.root_element_;
///        d.root_element_ = new deep::xml::element{root};
///    }
///}
///
///void deep::xml::document::append_child(const text &child)
///{
///    DEEPFW_D(this);
///    d.nodes_.push_back(new deep::xml::node{child});
///}
///
///void deep::xml::document::append_child(const cdata_section &child)
///{
///    DEEPFW_D(this);
///    d.nodes_.push_back(new deep::xml::node{child});
///}

deep::xml::element * deep::xml::document::get_root_element()
{
    DEEPFW_D(this);
    return d.root_element_;
}

const deep::xml::element * deep::xml::document::get_root_element() const
{
    DEEPFW_D(this);
    return d.root_element_;
}

deep::xml::node_list& deep::xml::document::get_node_list()
{
    DEEPFW_D(this);
    return d.nodes_;
}

const deep::xml::node_list& deep::xml::document::get_node_list() const
{
    DEEPFW_D(this);
    return d.nodes_;
}

deep::xml::document deep::xml::document::load(const deepfw::core::byte_array &bytes, deepfw::core::result_status &rs)
{
    return deep::xml::detail::load_document(bytes, rs);
}

deepfw::core::byte_array deep::xml::document::save(const deep::xml::document &document, deepfw::core::result_status &rs)
{
    return deep::xml::detail::save_xml(document, rs);
}

deep::xml::document& deep::xml::document::operator=(const deep::xml::document &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return *this;
}

deep::xml::document& deep::xml::document::operator=(deep::xml::document &&other)
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return *this;
}


deep::xml::node_list::iterator deep::xml::document::begin() { return deepfw::core::pimpl::get_data(this).nodes_.begin(); }
deep::xml::node_list::reverse_iterator deep::xml::document::rbegin() { return deepfw::core::pimpl::get_data(this).nodes_.rbegin(); }
deep::xml::node_list::const_iterator deep::xml::document::cbegin() const { return deepfw::core::pimpl::get_data(this).nodes_.cbegin(); }
deep::xml::node_list::const_reverse_iterator deep::xml::document::crbegin() const { return deepfw::core::pimpl::get_data(this).nodes_.crbegin(); }
deep::xml::node_list::iterator deep::xml::document::end() { return deepfw::core::pimpl::get_data(this).nodes_.end(); }
deep::xml::node_list::reverse_iterator deep::xml::document::rend() { return deepfw::core::pimpl::get_data(this).nodes_.rend(); }
deep::xml::node_list::const_iterator deep::xml::document::cend() const { return deepfw::core::pimpl::get_data(this).nodes_.cend(); }
deep::xml::node_list::const_reverse_iterator deep::xml::document::crend() const { return deepfw::core::pimpl::get_data(this).nodes_.crend(); }

deep::xml::node_list::const_iterator deep::xml::document::begin() const { return deepfw::core::pimpl::get_data(this).nodes_.cbegin(); }
deep::xml::node_list::const_reverse_iterator deep::xml::document::rbegin() const { return deepfw::core::pimpl::get_data(this).nodes_.crbegin(); }
deep::xml::node_list::const_iterator deep::xml::document::end() const { return deepfw::core::pimpl::get_data(this).nodes_.cend(); }
deep::xml::node_list::const_reverse_iterator deep::xml::document::rend() const { return deepfw::core::pimpl::get_data(this).nodes_.crend(); }

void deep::xml::document::remove_node(deep::xml::node * node)
{
    DEEPFW_D(this);
    d.nodes_.remove(node);
}

deep::xml::node_list::iterator deep::xml::document::insert_node(deep::xml::node_list::iterator pos, deep::xml::node &&ns)
{
    if(ns.get_type() == deep::xml::node_type::element)
        return this->insert_node(pos, std::move(deep::xml::node_cast<deep::xml::element&>(ns)));

    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{std::move(ns)});
}

deep::xml::node_list::iterator deep::xml::document::insert_node(deep::xml::node_list::iterator pos, const deep::xml::node &ns)
{
    if(ns.get_type() == deep::xml::node_type::element)
        return this->insert_node(pos, deep::xml::node_cast<const deep::xml::element&>(ns));

    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{ns});
}

deep::xml::node_list::iterator deep::xml::document::insert_node(deep::xml::node_list::iterator pos, deep::xml::element &&element)
{
    DEEPFW_D(this);

    if(d.root_element_ == nullptr) {
        auto n = new deep::xml::node{std::move(element)};
        d.root_element_ = deep::xml::node_cast<deep::xml::element *>(n);
        return d.nodes_.insert(pos, n);

    } else {
        auto it = std::find_if(this->begin(), this->end(), [&d](const deep::xml::node * node) {
            return node->get_type() == deep::xml::node_type::element && deep::xml::node_cast<const deep::xml::element *>(node) == d.root_element_;
        });

        delete *it;
        d.nodes_.erase(it);

        auto node = new deep::xml::node{std::move(element)};
        d.root_element_ = deep::xml::node_cast<deep::xml::element *>(node);

        return d.nodes_.insert(pos, node);
    }
}

deep::xml::node_list::iterator deep::xml::document::insert_node(deep::xml::node_list::iterator pos, const deep::xml::element &element)
{
    DEEPFW_D(this);

    if(d.root_element_ == nullptr) {
        auto n = new deep::xml::node{element};
        d.root_element_ = deep::xml::node_cast<deep::xml::element *>(n);
        return d.nodes_.insert(pos, n);

    } else {
        auto it = std::find_if(this->begin(), this->end(), [&d](const deep::xml::node * node) {
            return node->get_type() == deep::xml::node_type::element && deep::xml::node_cast<const deep::xml::element *>(node) == d.root_element_;
        });

        delete *it;
        d.nodes_.erase(it);

        auto node = new deep::xml::node{element};
        d.root_element_ = deep::xml::node_cast<deep::xml::element *>(node);

        return d.nodes_.insert(pos, node);
    }
}

deep::xml::node_list::iterator deep::xml::document::insert_node(deep::xml::node_list::iterator pos, deep::xml::text &&text)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{std::move(text)});
}

deep::xml::node_list::iterator deep::xml::document::insert_node(deep::xml::node_list::iterator pos, const deep::xml::text &text)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{text});
}

deep::xml::node_list::iterator deep::xml::document::insert_node(deep::xml::node_list::iterator pos, deep::xml::cdata_section &&cdata_section)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{std::move(cdata_section)});
}

deep::xml::node_list::iterator deep::xml::document::insert_node(deep::xml::node_list::iterator pos, const deep::xml::cdata_section &cdata_section)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{cdata_section});
}

void deep::xml::document::append_node(deep::xml::node &&ns)
{
    this->insert_node(this->end(), std::move(ns));
}

void deep::xml::document::append_node(const deep::xml::node &ns)
{
    this->insert_node(this->end(), ns);
}

void deep::xml::document::append_node(deep::xml::element &&element)
{
    this->insert_node(this->end(), std::move(element));
}

void deep::xml::document::append_node(const deep::xml::element &element)
{
    this->insert_node(this->end(), element);
}

void deep::xml::document::append_node(deep::xml::text &&text)
{
    this->insert_node(this->end(), std::move(text));
}

void deep::xml::document::append_node(const deep::xml::text &text)
{
    this->insert_node(this->end(), text);
}

void deep::xml::document::append_node(deep::xml::cdata_section &&cdata_section)
{
    this->insert_node(this->end(), std::move(cdata_section));
}

void deep::xml::document::append_node(const deep::xml::cdata_section &cdata_section)
{
    this->insert_node(this->end(), cdata_section);
}
