#include "deepfw/xml/element.hpp"

#include "deepfw/xml/range.hpp"
#include "deepfw/xml/node_cast.hpp"
#include "deepfw/xml/detail/save_xml.hpp"

#include "deepfw/core/utility.hpp"

#include <algorithm>
#include <iostream>

namespace {

class cyclic_copy_detector
{
public:
    explicit cyclic_copy_detector(const deep::xml::element * other) {
        this->my_other_ = other;
        if(this->exists(this->my_other_)) {
            deepfw::core::show_message_and_exit("Copia cíclica encontrada ao copiar um objeto element do xml", 1);
        } else {
            this->others_.push_back(this->my_other_);
        }
    }

    ~cyclic_copy_detector() {
        if(this->my_other_ != nullptr) {
            auto it = find_if(this->others_.begin(), this->others_.end(), [this](const deep::xml::element *e) {
                return e == this->my_other_;
            });

            if(it != this->others_.end())
                this->others_.erase(it);
        }
    }

private:

    bool exists(const deep::xml::element * other) const {
        return find_if(this->others_.begin(), this->others_.end(), [&other](const deep::xml::element *e) {
            return e == other;
        }) != this->others_.end();
    }

    const deep::xml::element *my_other_;
    static thread_local std::vector<const deep::xml::element *> others_;
};

thread_local std::vector<const deep::xml::element *> cyclic_copy_detector::others_ = {};

struct element_data {
    std::string name_;
    const deep::xml::namespace_id * associated_namespace_;
    deep::xml::attribute_list attributes_;
    deep::xml::namespace_list declared_namespaces_;
    deep::xml::node_list nodes_;

    const deep::xml::element * parent_;
};

template <typename A, typename E>
typename std::enable_if<
                std::is_pointer<E>::value &&
                std::is_const<A>::value == std::is_const<E>::value, A>::type
get_attribute_impl(E element, const std::string &name, const std::string &ns_prefix)
{
    for(auto &attr : deep::xml::attr_range(*element)) {
        auto ns = attr.get_associated_namespace();

        if( (ns == nullptr && ns_prefix.empty()) ||
            (ns != nullptr && ns->get_prefix() != ns_prefix))
            continue;

        if(attr.get_name() == name)
            return &attr;
    }

    return nullptr;
}

}

DEEPFW_DEFINE_PIMPL(deep::xml::element, element_data)

namespace {

void copy_namespace_list(deep::xml::element &target, const deep::xml::element &other)
{
    for(auto &d : other.get_declared_namespaces())
        target.insert_namespace(target.end_declared_namespace(), d);
}

void copy_associated_namespace(deep::xml::element &target, const deep::xml::element &other)
{
    if(other.get_associated_namespace() != nullptr) {
        const deep::xml::namespace_id * ns = target.find_visible_namespace(other.get_associated_namespace()->get_prefix());

        if(ns != nullptr) {
            target.set_associated_namespace(ns);
        } else {
            auto it = target.insert_namespace(target.end_declared_namespace(), *other.get_associated_namespace());
            target.set_associated_namespace(it);
        }

    } else if(target.get_parent() != nullptr &&
              target.get_parent()->get_associated_namespace() != nullptr &&
              target.get_parent()->get_associated_namespace()->get_prefix().empty()) {
        /* namespace associado sem prefixo */
        target.set_associated_namespace(target.get_parent()->get_associated_namespace());
    }

    return;
}

void copy_attribute_list(deep::xml::element &current, const deep::xml::element &other)
{
    deep::xml::attribute_list list;

    for(auto &other_attr : deep::xml::attr_range(other))
        current.insert_attribute(current.end_attribute(), other_attr);
}

void append_node(deep::xml::element &element, const deep::xml::node &node)
{
    switch(node.get_type()) {
    case deep::xml::node_type::document:
        //element.append_child(deep::xml::node_cast<const deep::xml::document &>(*node));
        break;

    case deep::xml::node_type::element:
        element.append_node(deep::xml::node_cast<const deep::xml::element &>(node));
        break;

    case deep::xml::node_type::text:
        element.append_node(deep::xml::node_cast<const deep::xml::text &>(node));
        break;

    case deep::xml::node_type::cdata_section:
        element.append_node(deep::xml::node_cast<const deep::xml::cdata_section &>(node));
        break;
    }
}

void copy_node_list(deep::xml::element &current, const deep::xml::element &other)
{
    for(auto &n : deep::xml::node_range(other))
        append_node(current, *n);
}

void copy_construct_element_impl(deep::xml::element &target, const deep::xml::element &other, const deep::xml::element * parent)
{
    target.set_name(other.get_name());
    deepfw::core::pimpl::get_data(&target).parent_ = parent;
    copy_namespace_list(target, other);
    copy_associated_namespace(target, other);
    copy_attribute_list(target, other);
    copy_node_list(target, other);
}

void change_parent_of_node_childs(deep::xml::element &root)
{
    for(auto &n : deep::xml::node_range(root)) {
        if(n->get_type() != deep::xml::node_type::element)
            continue;

        deep::xml::element &ref = deep::xml::node_cast<deep::xml::element&>(*n);
        deepfw::core::pimpl::get_data(&ref).parent_ = &root;
        change_parent_of_node_childs(ref);
    }
}

}

deep::xml::element::element(const std::string &name)
{
    deepfw::core::pimpl::construct_data(this, name, nullptr, deep::xml::attribute_list{}, deep::xml::namespace_list{}, deep::xml::node_list{}, nullptr);
}

deep::xml::element::element(const element &other)
{
    cyclic_copy_detector ccd_other{&other};

    deepfw::core::pimpl::construct_data(this);
    copy_construct_element_impl(*this, other, nullptr);
}

deep::xml::element::element(const deep::xml::element &other, const deep::xml::element * parent)
{
    cyclic_copy_detector ccd_other{&other};
    cyclic_copy_detector ccd_parent{parent};

    deepfw::core::pimpl::construct_data(this);
    copy_construct_element_impl(*this, other, parent);
}

deep::xml::element::element(element &&other) noexcept
{
    cyclic_copy_detector ccd_other{&other};

    deepfw::core::pimpl::move_construct_data(this, &other);
    change_parent_of_node_childs(*this);
}

deep::xml::element::element(deep::xml::element &&other, const deep::xml::element * parent)
{
    cyclic_copy_detector ccd_other{&other};
    cyclic_copy_detector ccd_parent{parent};

    /* depois do move_construct_data, o atributo associated_namespace_ se tornará inválido, */
    /* logo para garantir que o namespace não seja perdido, o mesmo é armazenado antes do move */
    const deep::xml::namespace_id * ns = other.get_associated_namespace();

    deepfw::core::pimpl::move_construct_data(this, &other);
    DEEPFW_D(this);

    d.parent_ = parent;
    if(ns != nullptr) {
        auto it = this->find_visible_namespace(ns->get_prefix());

        if(it != nullptr)
            d.associated_namespace_ = &*it;

    } else if(parent->get_associated_namespace() != nullptr && parent->get_associated_namespace()->get_prefix().empty()) {
        d.associated_namespace_ = parent->get_associated_namespace();
    }

    change_parent_of_node_childs(*this);
}

deep::xml::element::~element()
{
    for(auto &n : deep::xml::node_range(*this))
        delete n;

    deepfw::core::pimpl::destruct_data(this);
}

std::string deep::xml::element::get_name() const
{
    DEEPFW_D(this);
    return d.name_;
}

void deep::xml::element::set_name(const std::string &name)
{
    DEEPFW_D(this);
    d.name_ = name;
}

deep::xml::namespace_list& deep::xml::element::get_declared_namespaces()
{
    DEEPFW_D(this);
    return d.declared_namespaces_;
}

const deep::xml::namespace_list& deep::xml::element::get_declared_namespaces() const
{
    DEEPFW_D(this);
    return d.declared_namespaces_;
}

void deep::xml::element::set_associated_namespace(const deep::xml::namespace_id * namespace_id)
{
    DEEPFW_D(this);
    d.associated_namespace_ = namespace_id;
}

void deep::xml::element::set_associated_namespace(const deep::xml::namespace_list::const_iterator &namespace_id)
{
    DEEPFW_D(this);
    d.associated_namespace_ = &(*namespace_id);
}

void deep::xml::element::set_associated_namespace(const std::string &prefix)
{
    DEEPFW_D(this);
    d.associated_namespace_ = this->find_visible_namespace(prefix);
}

const deep::xml::namespace_id * deep::xml::element::get_associated_namespace() const
{
    DEEPFW_D(this);
    return d.associated_namespace_;
}

deep::xml::attribute * deep::xml::element::get_attribute(const std::string &name, const std::string &ns_prefix)
{
    return get_attribute_impl<deep::xml::attribute*>(this, name, ns_prefix);
}

const deep::xml::attribute * deep::xml::element::get_attribute(const std::string &name, const std::string &ns_prefix) const
{
    return get_attribute_impl<const deep::xml::attribute*>(this, name, ns_prefix);
}

deep::xml::attribute_list& deep::xml::element::get_attribute_list()
{
    DEEPFW_D(this);
    return d.attributes_;
}

const deep::xml::attribute_list& deep::xml::element::get_attribute_list() const
{
    DEEPFW_D(this);
    return d.attributes_;
}

deep::xml::node_list& deep::xml::element::get_nodes()
{
    DEEPFW_D(this);
    return d.nodes_;
}

const deep::xml::node_list& deep::xml::element::get_nodes() const
{
    DEEPFW_D(this);
    return d.nodes_;
}

const deep::xml::element * deep::xml::element::get_parent() const
{
    DEEPFW_D(this);
    return d.parent_;
}

deepfw::core::byte_array deep::xml::element::save(const deep::xml::element &element, deepfw::core::result_status &rs)
{
    deep::xml::document doc;
    doc.append_node(element);
    return deep::xml::detail::save_xml(doc, rs);
}

deep::xml::element& deep::xml::element::operator=(const element &other)
{
    DEEPFW_D(this);
    d.associated_namespace_ = nullptr;
    d.declared_namespaces_.clear();

    for(auto &n : d.nodes_) delete n;
    d.nodes_.clear();

    cyclic_copy_detector ccd{&other};
    copy_construct_element_impl(*this, other, this->get_parent());

    return * this;
}

deep::xml::element& deep::xml::element::operator=(element &&other)
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return *this;
}

deep::xml::element& deep::xml::element::create_element_child(const std::string &name)
{
    DEEPFW_D(this);

    auto n = new deep::xml::node{deep::xml::element{name}};
    deep::xml::element &ref = deep::xml::node_cast<deep::xml::element&>(*n);
    deepfw::core::pimpl::get_data(&ref).parent_ = this;

    if(d.associated_namespace_ != nullptr && d.associated_namespace_->get_prefix().empty())
        ref.set_associated_namespace(d.associated_namespace_);

    d.nodes_.insert(d.nodes_.end(), n);
    return ref;
}

deep::xml::text& deep::xml::element::create_text_child(const std::string &value)
{
    DEEPFW_D(this);

    auto n = new deep::xml::node{deep::xml::text{value}};
    d.nodes_.insert(d.nodes_.end(), n);
    return deep::xml::node_cast<deep::xml::text&>(*n);
}

deep::xml::cdata_section& deep::xml::element::create_cdata_section_child(const std::string &value)
{
    DEEPFW_D(this);

    auto n = new deep::xml::node{deep::xml::cdata_section{value}};
    d.nodes_.insert(d.nodes_.end(), n);
    return deep::xml::node_cast<deep::xml::cdata_section&>(*n);
}

void deep::xml::element::traverse_childs(std::function<bool(const deep::xml::node *n)> predicate) const
{
    DEEPFW_D(this);
    for(auto n : d.nodes_) {
        predicate(n);
        if(n->get_type() == deep::xml::node_type::element)
            deep::xml::node_cast<const deep::xml::element *>(n)->traverse_childs(predicate);
    }
}

void deep::xml::element::traverse_childs(std::function<bool(deep::xml::node *n)> predicate)
{
    DEEPFW_D(this);
    for(auto n : d.nodes_) {
        predicate(n);
        if(n->get_type() == deep::xml::node_type::element)
            deep::xml::node_cast<deep::xml::element *>(n)->traverse_childs(predicate);
    }
}

deep::xml::namespace_list::iterator deep::xml::element::begin_declared_namespace() { return deepfw::core::pimpl::get_data(this).declared_namespaces_.begin(); }
deep::xml::namespace_list::reverse_iterator deep::xml::element::rbegin_declared_namespace() { return deepfw::core::pimpl::get_data(this).declared_namespaces_.rbegin(); }
deep::xml::namespace_list::const_iterator deep::xml::element::cbegin_declared_namespace() const { return deepfw::core::pimpl::get_data(this).declared_namespaces_.cbegin(); }
deep::xml::namespace_list::const_reverse_iterator deep::xml::element::crbegin_declared_namespace() const { return deepfw::core::pimpl::get_data(this).declared_namespaces_.crbegin(); }
deep::xml::namespace_list::iterator deep::xml::element::end_declared_namespace() { return deepfw::core::pimpl::get_data(this).declared_namespaces_.end(); }
deep::xml::namespace_list::reverse_iterator deep::xml::element::rend_declared_namespace() { return deepfw::core::pimpl::get_data(this).declared_namespaces_.rend(); }
deep::xml::namespace_list::const_iterator deep::xml::element::cend_declared_namespace() const { return deepfw::core::pimpl::get_data(this).declared_namespaces_.cend(); }
deep::xml::namespace_list::const_reverse_iterator deep::xml::element::crend_declared_namespace() const { return deepfw::core::pimpl::get_data(this).declared_namespaces_.crend(); }

const deep::xml::namespace_id * deep::xml::element::find_visible_namespace(const std::string &prefix) const
{
    const deep::xml::element * current = this;

    while (current != nullptr) {
        deep::xml::namespace_list::const_iterator it = current->find_declared_namespace(prefix);

        if(it != current->end_declared_namespace())
            return &(*it);

        current = current->get_parent();
    }

    return nullptr;
}

deep::xml::namespace_list::iterator deep::xml::element::find_declared_namespace(const std::string &prefix)
{
    /* template */
    return std::find_if(this->begin_declared_namespace(), this->end_declared_namespace(), [&prefix](const deep::xml::namespace_id &ns) {
        return ns.get_prefix() == prefix;
    });
}

deep::xml::namespace_list::const_iterator deep::xml::element::find_declared_namespace(const std::string &prefix) const
{
    /* template */
    return std::find_if(this->begin_declared_namespace(), this->end_declared_namespace(), [&prefix](const deep::xml::namespace_id &ns) {
        return ns.get_prefix() == prefix;
    });
}

void deep::xml::element::remove_namespace(const std::string &prefix)
{
    auto it = this->find_declared_namespace(prefix);
    if(it != this->end_declared_namespace())
        deepfw::core::pimpl::get_data(this).declared_namespaces_.erase(it);
}

void deep::xml::element::erase_namespace(deep::xml::namespace_list::iterator it)
{
    DEEPFW_D(this);
    d.declared_namespaces_.erase(it);
}

deep::xml::namespace_list::iterator deep::xml::element::insert_namespace(deep::xml::namespace_list::iterator pos, deep::xml::namespace_id &&ns)
{
    return deepfw::core::pimpl::get_data(this).declared_namespaces_.insert(pos, deep::xml::namespace_id{std::move(ns)});
}

deep::xml::namespace_list::iterator deep::xml::element::insert_namespace(deep::xml::namespace_list::iterator pos, const deep::xml::namespace_id &ns)
{
    return deepfw::core::pimpl::get_data(this).declared_namespaces_.insert(pos, deep::xml::namespace_id{ns});
}

deep::xml::namespace_list::iterator deep::xml::element::insert_namespace(deep::xml::namespace_list::iterator pos, const std::string &prefix, const std::string &uri)
{
    DEEPFW_D(this);
    auto it = deepfw::core::pimpl::get_data(this).declared_namespaces_.insert(pos, deep::xml::namespace_id{prefix, uri});

    if(prefix.empty())
        d.associated_namespace_ = &*it;

    return it;
}

void deep::xml::element::append_namespace(deep::xml::namespace_id &&ns)
{
    this->insert_namespace(this->end_declared_namespace(), std::move(ns));
}

void deep::xml::element::append_namespace(const deep::xml::namespace_id &ns)
{
    this->insert_namespace(this->end_declared_namespace(), ns);
}

void deep::xml::element::append_namespace(const std::string &prefix, const std::string &uri)
{
    this->insert_namespace(this->end_declared_namespace(), prefix, uri);
}

deep::xml::attribute_list::iterator deep::xml::element::begin_attribute() { return deepfw::core::pimpl::get_data(this).attributes_.begin(); }
deep::xml::attribute_list::reverse_iterator deep::xml::element::rbegin_attribute() { return deepfw::core::pimpl::get_data(this).attributes_.rbegin(); }
deep::xml::attribute_list::const_iterator deep::xml::element::cbegin_attribute() const { return deepfw::core::pimpl::get_data(this).attributes_.cbegin(); }
deep::xml::attribute_list::const_reverse_iterator deep::xml::element::crbegin_attribute() const { return deepfw::core::pimpl::get_data(this).attributes_.crbegin(); }
deep::xml::attribute_list::iterator deep::xml::element::end_attribute() { return deepfw::core::pimpl::get_data(this).attributes_.end(); }
deep::xml::attribute_list::reverse_iterator deep::xml::element::rend_attribute() { return deepfw::core::pimpl::get_data(this).attributes_.rend(); }
deep::xml::attribute_list::const_iterator deep::xml::element::cend_attribute() const { return deepfw::core::pimpl::get_data(this).attributes_.cend(); }
deep::xml::attribute_list::const_reverse_iterator deep::xml::element::crend_attribute() const { return deepfw::core::pimpl::get_data(this).attributes_.crend(); }

deep::xml::attribute_list::iterator deep::xml::element::find_attribute(const std::string &name)
{
    return std::find_if(this->begin_attribute(), this->end_attribute(), [&name](const deep::xml::attribute &attr) {
        return attr.get_name() == name;
    });
}

deep::xml::attribute_list::const_iterator deep::xml::element::find_attribute(const std::string &name) const
{
    return std::find_if(this->begin_attribute(), this->end_attribute(), [&name](const deep::xml::attribute &attr) {
        return attr.get_name() == name;
    });
}

void deep::xml::element::remove_attribute(const std::string &name)
{
    auto it = this->find_attribute(name);
    if(it != this->end_attribute())
        deepfw::core::pimpl::get_data(this).attributes_.erase(it);
}

void deep::xml::element::erase_attribute(deep::xml::attribute_list::iterator it)
{
    DEEPFW_D(this);
    d.attributes_.erase(it);
}

deep::xml::attribute_list::iterator deep::xml::element::insert_attribute(deep::xml::attribute_list::iterator pos, deep::xml::attribute &&attr)
{
    deep::xml::attribute_list::iterator it = deepfw::core::pimpl::get_data(this).attributes_.insert(pos, deep::xml::attribute{std::move(attr)});

    if(attr.get_associated_namespace() != nullptr)
        it->set_associated_namespace(this->find_visible_namespace(attr.get_associated_namespace()->get_prefix()));

    return it;
}

deep::xml::attribute_list::iterator deep::xml::element::insert_attribute(deep::xml::attribute_list::iterator pos, const deep::xml::attribute &attr)
{
    deep::xml::attribute_list::iterator it = deepfw::core::pimpl::get_data(this).attributes_.insert(pos, deep::xml::attribute{attr, this});

    if(attr.get_associated_namespace() != nullptr) {
        const deep::xml::namespace_id * ns = this->find_visible_namespace(attr.get_associated_namespace()->get_prefix());
        if(ns == nullptr)
            ns = &*this->insert_namespace(this->end_declared_namespace(), attr.get_associated_namespace()->get_prefix(), attr.get_associated_namespace()->get_uri());

        it->set_associated_namespace(ns);
    }

    return it;
}

deep::xml::attribute_list::iterator deep::xml::element::insert_attribute(deep::xml::attribute_list::iterator pos, const std::string &name, const std::string &value)
{
    return deepfw::core::pimpl::get_data(this).attributes_.insert(pos, deep::xml::attribute{this, name, value});
}

void deep::xml::element::append_attribute(deep::xml::attribute &&attr)
{
    this->insert_attribute(this->end_attribute(), std::move(attr));
}

void deep::xml::element::append_attribute(const deep::xml::attribute &attr)
{
    this->insert_attribute(this->end_attribute(), attr);
}

void deep::xml::element::append_attribute(const std::string &name, const std::string &value)
{
    this->insert_attribute(this->end_attribute(), name, value);
}


deep::xml::node_list::iterator deep::xml::element::begin_nodes() { return deepfw::core::pimpl::get_data(this).nodes_.begin(); }
deep::xml::node_list::reverse_iterator deep::xml::element::rbegin_nodes() { return deepfw::core::pimpl::get_data(this).nodes_.rbegin(); }
deep::xml::node_list::const_iterator deep::xml::element::cbegin_nodes() const { return deepfw::core::pimpl::get_data(this).nodes_.cbegin(); }
deep::xml::node_list::const_reverse_iterator deep::xml::element::crbegin_nodes() const { return deepfw::core::pimpl::get_data(this).nodes_.crbegin(); }
deep::xml::node_list::iterator deep::xml::element::end_nodes() { return deepfw::core::pimpl::get_data(this).nodes_.end(); }
deep::xml::node_list::reverse_iterator deep::xml::element::rend_nodes() { return deepfw::core::pimpl::get_data(this).nodes_.rend(); }
deep::xml::node_list::const_iterator deep::xml::element::cend_nodes() const { return deepfw::core::pimpl::get_data(this).nodes_.cend(); }
deep::xml::node_list::const_reverse_iterator deep::xml::element::crend_nodes() const { return deepfw::core::pimpl::get_data(this).nodes_.crend(); }

deep::xml::node_list::iterator deep::xml::element::find_element(const std::string &name)
{
    return std::find_if(this->begin_nodes(), this->end_nodes(), [&name](const deep::xml::node * node) {
        return node->get_type() == deep::xml::node_type::element && deep::xml::node_cast<const deep::xml::element*>(node)->get_name() == name;
    });
}

deep::xml::node_list::const_iterator deep::xml::element::find_element(const std::string &name) const
{
    return std::find_if(this->begin_nodes(), this->end_nodes(), [&name](const deep::xml::node * node) {
        return node->get_type() == deep::xml::node_type::element && deep::xml::node_cast<const deep::xml::element*>(node)->get_name() == name;
    });
}

void deep::xml::element::remove_node(deep::xml::node * node)
{
    DEEPFW_D(this);
    d.nodes_.remove(node);
}

void deep::xml::element::erase_node(deep::xml::node_list::iterator it)
{
    DEEPFW_D(this);
    d.nodes_.erase(it);
}

deep::xml::node_list::iterator deep::xml::element::insert_node(deep::xml::node_list::iterator pos, deep::xml::node &&ns)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{std::move(ns)});
}

deep::xml::node_list::iterator deep::xml::element::insert_node(deep::xml::node_list::iterator pos, const deep::xml::node &ns)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{ns});
}

deep::xml::node_list::iterator deep::xml::element::insert_node(deep::xml::node_list::iterator pos, deep::xml::element &&element)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{deep::xml::element{std::move(element), this}});
}

deep::xml::node_list::iterator deep::xml::element::insert_node(deep::xml::node_list::iterator pos, const deep::xml::element &element)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{deep::xml::element{element, this}});
}

deep::xml::node_list::iterator deep::xml::element::insert_node(deep::xml::node_list::iterator pos, deep::xml::text &&text)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{std::move(text)});
}

deep::xml::node_list::iterator deep::xml::element::insert_node(deep::xml::node_list::iterator pos, const deep::xml::text &text)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{text});
}

deep::xml::node_list::iterator deep::xml::element::insert_node(deep::xml::node_list::iterator pos, deep::xml::cdata_section &&cdata_section)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{std::move(cdata_section)});
}

deep::xml::node_list::iterator deep::xml::element::insert_node(deep::xml::node_list::iterator pos, const deep::xml::cdata_section &cdata_section)
{
    return deepfw::core::pimpl::get_data(this).nodes_.insert(pos, new deep::xml::node{cdata_section});
}

void deep::xml::element::append_node(deep::xml::node &&ns)
{
    this->insert_node(this->end_nodes(), std::move(ns));
}

void deep::xml::element::append_node(const deep::xml::node &ns)
{
    this->insert_node(this->end_nodes(), ns);
}

void deep::xml::element::append_node(deep::xml::element &&element)
{
    this->insert_node(this->end_nodes(), deep::xml::element{std::move(element), this});
}

void deep::xml::element::append_node(const deep::xml::element &element)
{
    this->insert_node(this->end_nodes(), deep::xml::element{element, this});
}

void deep::xml::element::append_node(deep::xml::text &&text)
{
    this->insert_node(this->end_nodes(), std::move(text));
}

void deep::xml::element::append_node(const deep::xml::text &text)
{
    this->insert_node(this->end_nodes(), text);
}

void deep::xml::element::append_node(deep::xml::cdata_section &&cdata_section)
{
    this->insert_node(this->end_nodes(), std::move(cdata_section));
}

void deep::xml::element::append_node(const deep::xml::cdata_section &cdata_section)
{
    this->insert_node(this->end_nodes(), cdata_section);
}

deep::xml::namespace_list::const_iterator deep::xml::element::begin_declared_namespace() const { return deepfw::core::pimpl::get_data(this).declared_namespaces_.cbegin(); }
deep::xml::namespace_list::const_reverse_iterator deep::xml::element::rbegin_declared_namespace() const { return deepfw::core::pimpl::get_data(this).declared_namespaces_.crbegin(); }
deep::xml::namespace_list::const_iterator deep::xml::element::end_declared_namespace() const { return deepfw::core::pimpl::get_data(this).declared_namespaces_.cend(); }
deep::xml::namespace_list::const_reverse_iterator deep::xml::element::rend_declared_namespace() const { return deepfw::core::pimpl::get_data(this).declared_namespaces_.crend(); }

deep::xml::attribute_list::const_iterator deep::xml::element::begin_attribute() const { return deepfw::core::pimpl::get_data(this).attributes_.cbegin(); }
deep::xml::attribute_list::const_reverse_iterator deep::xml::element::rbegin_attribute() const { return deepfw::core::pimpl::get_data(this).attributes_.crbegin(); }
deep::xml::attribute_list::const_iterator deep::xml::element::end_attribute() const { return deepfw::core::pimpl::get_data(this).attributes_.cend(); }
deep::xml::attribute_list::const_reverse_iterator deep::xml::element::rend_attribute() const { return deepfw::core::pimpl::get_data(this).attributes_.crend(); }

deep::xml::node_list::const_iterator deep::xml::element::begin_nodes() const { return deepfw::core::pimpl::get_data(this).nodes_.cbegin(); }
deep::xml::node_list::const_reverse_iterator deep::xml::element::rbegin_nodes() const { return deepfw::core::pimpl::get_data(this).nodes_.crbegin(); }
deep::xml::node_list::const_iterator deep::xml::element::end_nodes() const { return deepfw::core::pimpl::get_data(this).nodes_.cend(); }
deep::xml::node_list::const_reverse_iterator deep::xml::element::rend_nodes() const { return deepfw::core::pimpl::get_data(this).nodes_.crend(); }


