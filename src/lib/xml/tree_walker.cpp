#include "deep/xml/tree_walker.hpp"

#include "deep/xml/cdata_section.hpp"
#include "deep/xml/document.hpp"
#include "deep/xml/element.hpp"
#include "deep/xml/text.hpp"
#include "deep/xml/result_category.hpp"

#include <vector>

namespace  {

template <typename PublicWalker, bool UseConstNodes>
class tree_walker_data
{
    template <bool B, typename T>
    using apply_const_if = std::conditional_t<B, std::add_const_t<T>, T>;

public:
    explicit tree_walker_data(PublicWalker * public_walker) : public_walker_(public_walker){}

    void traverse_document(apply_const_if<UseConstNodes, deep::xml::document> &doc, deep::core::result::stack &rs) {
        apply_const_if<UseConstNodes, deep::xml::element> * root = doc.get_root_element();
        if(root == nullptr) {
            rs.assign(deep::xml::tree_result_code::root_element_not_exists_t());
            return;
        }

        this->traverse_element(*root, rs);
    }

    void traverse_element(apply_const_if<UseConstNodes, deep::xml::element> &e, deep::core::result::stack &rs) {
        this->current_path_components_.push_back(e.get_name());

        if(this->public_walker_->begin_visit_node(e, rs)) {
            this->visit_children(e, rs);
            this->public_walker_->end_visit_node(e, rs);
        }

        this->current_path_components_.pop_back();
    }

    std::string get_current_path() const {
        std::string current_path;

        for(const std::string &component : this->current_path_components_) {
            if(!current_path.empty())
                current_path += '/';

            current_path += component;
        }

        return current_path;
    }

    PublicWalker * public_walker_;

private:
    void select_and_visit(apply_const_if<UseConstNodes, deep::xml::node> &n, deep::core::result::stack &rs) {
        switch(n.get_type()) {
        case deep::xml::node_type::element: {
            this->traverse_element(*n.as_element(), rs);
            break;
        }

        case deep::xml::node_type::text:
            this->public_walker_->visit_node(*n.as_text(), rs);
            break;

        case deep::xml::node_type::cdata_section:
            this->public_walker_->visit_node(*n.as_cdata_section(), rs);
            break;
        }
    }

    void visit_children(apply_const_if<UseConstNodes, deep::xml::element> &e, deep::core::result::stack &rs) {
        for(decltype(auto) child : e.get_node_range()) {
            this->select_and_visit(child, rs);

            if(rs.has_failed())
                break;
        }
    }

    std::vector<std::string> current_path_components_;
};

}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::tree_walker::data
{
    data(deep::xml::tree_walker * public_walker) : internal_walker_(public_walker) {}
    tree_walker_data<deep::xml::tree_walker, true> internal_walker_;
};

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::mutable_tree_walker::data
{
    data(deep::xml::mutable_tree_walker * public_walker) : internal_mutable_walker_(public_walker) {}
    tree_walker_data<deep::xml::mutable_tree_walker, false> internal_mutable_walker_;
};

/* walker */
deep::xml::tree_walker::tree_walker()
    : impl_(deep::core::in_place_t(), this)
{
}

deep::xml::tree_walker::tree_walker(const deep::xml::tree_walker &) = default;
deep::xml::tree_walker::~tree_walker() = default;

void deep::xml::tree_walker::traverse_document(const deep::xml::document &doc, deep::core::result::stack &rs)
{
    this->impl_->internal_walker_.traverse_document(doc, rs);
}

void deep::xml::tree_walker::traverse_element(const  deep::xml::element &e, deep::core::result::stack &rs)
{
    this->impl_->internal_walker_.traverse_element(e, rs);
}

deep::xml::tree_walker &deep::xml::tree_walker::operator=(const deep::xml::tree_walker &other)
{
    this->impl_ = other.impl_;
    return *this;
}

std::string deep::xml::tree_walker::get_current_path() const
{
    return this->impl_->internal_walker_.get_current_path();
}

/* mutable_walker */
deep::xml::mutable_tree_walker::mutable_tree_walker()
    : impl_(deep::core::in_place_t(), this)
{
}

deep::xml::mutable_tree_walker::mutable_tree_walker(const deep::xml::mutable_tree_walker &) = default;
deep::xml::mutable_tree_walker::~mutable_tree_walker() = default;

void deep::xml::mutable_tree_walker::traverse_document(deep::xml::document &doc, deep::core::result::stack &rs)
{
    this->impl_->internal_mutable_walker_.traverse_document(doc, rs);
}

void deep::xml::mutable_tree_walker::traverse_element(deep::xml::element &e, deep::core::result::stack &rs)
{
    this->impl_->internal_mutable_walker_.traverse_element(e, rs);
}

std::string deep::xml::mutable_tree_walker::get_current_path() const
{
    return this->impl_->internal_mutable_walker_.get_current_path();
}

deep::xml::mutable_tree_walker &deep::xml::mutable_tree_walker::operator=(const deep::xml::mutable_tree_walker &other)
{
    this->impl_ = other.impl_;
    return *this;
}
