#include "deepfw/xml/walker.hpp"

#include "deepfw/xml/document.hpp"
#include "deepfw/xml/cdata_section.hpp"
#include "deepfw/xml/text.hpp"

namespace  {

template <typename PublicWalker, bool UseConstNodes>
class walker_data
{
    template <bool B, typename T>
    using apply_const_if = std::conditional_t<B, std::add_const_t<T>, T>;

public:
    explicit walker_data(PublicWalker * public_walker) : public_walker_(public_walker){}

    void traverse_document(apply_const_if<UseConstNodes, deepfw::xml::document> &doc, deepfw::core::result_status &rs) {
        for(decltype(auto) n_ref : doc) {
            this->select_and_visit(n_ref.get(), rs);

            if(rs.has_failed())
                break;
        }
    }

    void traverse_element(apply_const_if<UseConstNodes, deepfw::xml::element> &e, deepfw::core::result_status &rs) {
        this->select_and_visit(e, rs);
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
    void select_and_visit(apply_const_if<UseConstNodes, deepfw::xml::node> &n, deepfw::core::result_status &rs) {
        switch(n.type()) {
        case deepfw::xml::node_type::element: {
            decltype(auto) el = deepfw::xml::node_cast<apply_const_if<UseConstNodes, deepfw::xml::element> &>(n);

            this->current_path_components_.push_back(el.name());

            if(this->public_walker_->begin_visit_node(el, rs)) {
                this->visit_children(el, rs);
                this->public_walker_->end_visit_node(el, rs);
            }

            this->current_path_components_.pop_back();

            break;
        }

        case deepfw::xml::node_type::text:
            this->public_walker_->visit_node(deepfw::xml::node_cast<apply_const_if<UseConstNodes, deepfw::xml::text> &>(n), rs);
            break;

        case deepfw::xml::node_type::cdata_section:
            this->public_walker_->visit_node(deepfw::xml::node_cast<apply_const_if<UseConstNodes, deepfw::xml::cdata_section> &>(n), rs);
            break;

        case deepfw::xml::node_type::document:
            /* FIXME: throw internal error */
            break;
        }
    }

    void visit_children(apply_const_if<UseConstNodes, deepfw::xml::element> &e, deepfw::core::result_status &rs) {
        for(decltype(auto) n_ref : e) {
            this->select_and_visit(n_ref.get(), rs);

            if(rs.has_failed())
                break;
        }
    }

    std::vector<std::string> current_path_components_;
};

typedef walker_data<deepfw::xml::walker, true> internal_walker;
typedef walker_data<deepfw::xml::mutable_walker, false> internal_mutable_walker;

}

DEEPFW_DEFINE_PIMPL(deepfw::xml::walker, internal_walker)
DEEPFW_DEFINE_PIMPL(deepfw::xml::mutable_walker, internal_mutable_walker)

/* walker */
deepfw::xml::walker::walker()
{
    deepfw::core::pimpl::construct_data(this, this);
}

deepfw::xml::walker::walker(const deepfw::xml::walker &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other).public_walker_ = this;
}

deepfw::xml::walker::~walker()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deepfw::xml::walker::traverse_document(const deepfw::xml::document &doc, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);
    d.traverse_document(doc, rs);
}

void deepfw::xml::walker::traverse_element(const  deepfw::xml::element &e, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);
    d.traverse_element(e, rs);
}

deepfw::xml::walker &deepfw::xml::walker::operator=(const deepfw::xml::walker &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    DEEPFW_D(this);
    d.public_walker_ = this;

    return *this;
}

std::string deepfw::xml::walker::get_current_path() const
{
    DEEPFW_D(this);
    return d.get_current_path();
}


/* mutable_walker */
deepfw::xml::mutable_walker::mutable_walker()
{
    deepfw::core::pimpl::construct_data(this, this);
}

deepfw::xml::mutable_walker::mutable_walker(const deepfw::xml::mutable_walker &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other).public_walker_ = this;
}

deepfw::xml::mutable_walker::~mutable_walker()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deepfw::xml::mutable_walker::traverse_document(deepfw::xml::document &doc, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);
    d.traverse_document(doc, rs);
}

void deepfw::xml::mutable_walker::traverse_element( deepfw::xml::element &e, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);
    d.traverse_element(e, rs);
}

std::string deepfw::xml::mutable_walker::get_current_path() const
{
    DEEPFW_D(this);
    return d.get_current_path();
}

deepfw::xml::mutable_walker &deepfw::xml::mutable_walker::operator=(const deepfw::xml::mutable_walker &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    DEEPFW_D(this);
    d.public_walker_ = this;

    return *this;
}


