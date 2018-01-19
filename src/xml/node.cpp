#include "deepfw/xml/node.hpp"
#include "deepfw/xml/detail/backend.hpp"

#include "deepfw/launcher/dependency_registry.hpp"

namespace {

class test_deps final : public deepfw::launcher::abstract_library_dependency
{
public:
    deepfw::launcher::third_party_library get_3rdparty_library() const noexcept override {
        return deepfw::launcher::third_party_library::libxml2;
    }
};

}

static test_deps askdhhsajkadsjdas;

deepfw::xml::node::iterator deepfw::xml::node::begin()
{
    return this->cbegin().it_;
}

deepfw::xml::node::const_iterator deepfw::xml::node::begin() const
{
    return this->cbegin();
}

deepfw::xml::node::const_iterator deepfw::xml::node::cbegin() const
{
    deepfw::xml::detail::node_iterator_storage it_storage;

    this->ctx_.get_iterator_handler().construct_begin(it_storage, this->storage_);

    deepfw::xml::node::const_iterator it(this->ctx_, it_storage);

    this->ctx_.get_iterator_handler().destruct(it_storage);

    return it;
}

deepfw::xml::node::iterator deepfw::xml::node::end()
{
    return this->cend().it_;
}

deepfw::xml::node::const_iterator deepfw::xml::node::end() const
{
    return this->cend();
}

deepfw::xml::node::const_iterator deepfw::xml::node::cend() const
{
    deepfw::xml::detail::node_iterator_storage it_storage;

    this->ctx_.get_iterator_handler().construct_end(it_storage, this->storage_);

    deepfw::xml::node::const_iterator it(this->ctx_, it_storage);

    this->ctx_.get_iterator_handler().destruct(it_storage);

    return it;
}

deepfw::xml::node::reverse_iterator deepfw::xml::node::rbegin()
{
    return deepfw::xml::node::reverse_iterator(this->end());
}

deepfw::xml::node::const_reverse_iterator deepfw::xml::node::rbegin() const
{
    return deepfw::xml::node::const_reverse_iterator(this->end());
}

deepfw::xml::node::const_reverse_iterator deepfw::xml::node::crbegin() const
{
    return deepfw::xml::node::const_reverse_iterator(this->cend());
}

deepfw::xml::node::reverse_iterator deepfw::xml::node::rend()
{
    return deepfw::xml::node::reverse_iterator(this->begin());
}

deepfw::xml::node::const_reverse_iterator deepfw::xml::node::rend() const
{
    return deepfw::xml::node::const_reverse_iterator(this->begin());
}

deepfw::xml::node::const_reverse_iterator deepfw::xml::node::crend() const
{
    return deepfw::xml::node::const_reverse_iterator(this->cbegin());
}

std::string deepfw::xml::node::name() const
{
    /* Informações obtidas do link: https://www.w3.org/TR/2004/REC-DOM-Level-3-Core-20040407/core.html#ID-1841493061 */

    switch(this->type()) {
    case deepfw::xml::node_type::document:
        return "#document";

    case deepfw::xml::node_type::element:
        return this->ctx_.get_element_handler().get_name(this->storage_);

    case deepfw::xml::node_type::text:
        return "#text";

    case deepfw::xml::node_type::cdata_section:
        return "#cdata-section";
    }

    /* FIXME: utilizar assert/__builtin_unreachable */
    return std::string();
}

std::string deepfw::xml::node::value() const
{
    /* Informações obtidas do link: https://www.w3.org/TR/2004/REC-DOM-Level-3-Core-20040407/core.html#ID-1841493061 */

    switch(this->ctx_.get_node_handler().get_node_type(this->storage_)) {
    case deepfw::xml::node_type::document:
    case deepfw::xml::node_type::element:
        break;

    case deepfw::xml::node_type::text:
        return this->ctx_.get_text_handler().get_contents(this->storage_);

    case deepfw::xml::node_type::cdata_section:
        return this->ctx_.get_cdata_section_handler().get_contents(this->storage_);
    }

    return std::string();
}

deepfw::xml::node_type deepfw::xml::node::type() const
{
    return this->ctx_.get_node_handler().get_node_type(this->storage_);
}

void deepfw::xml::node::append_node(deepfw::xml::node &n)
{
    this->append_node(deepfw::xml::node_ref<deepfw::xml::node>(n));
}

void deepfw::xml::node::append_node(deepfw::xml::node_ref<deepfw::xml::node> n)
{
    /*
    * FIXME: realizar as verificações para não tentar adicionar nós que
    *        não faça sentido (adicionar documento no elemento, por exemplo).
    */

    switch(this->ctx_.get_node_handler().get_node_type(this->storage_)) {
    case deepfw::xml::node_type::document:
        this->ctx_.get_document_handler().append_child(this->get_storage(), n.get().get_storage());
        break;

    case deepfw::xml::node_type::element:
        this->ctx_.get_element_handler().append_child(this->get_storage(), n.get().get_storage());
        break;

    case deepfw::xml::node_type::text:
        /* FIXME: concatenar o conteudo caso o nó adicionado for um text */
        break;

    case deepfw::xml::node_type::cdata_section:
        /* FIXME: concatenar o conteudo caso o nó adicionado for um cdata_section */
        break;
    }
}

deepfw::xml::node::node(deepfw::xml::detail::backend_context &c) : ctx_(c)
{
}

deepfw::xml::node::~node()
{
}

deepfw::xml::detail::backend_context &deepfw::xml::node::get_context() const
{
    return this->ctx_;
}

deepfw::xml::detail::node_storage &deepfw::xml::node::get_storage()
{
    return this->storage_;
}

const deepfw::xml::detail::node_storage &deepfw::xml::node::get_storage() const
{
    return this->storage_;
}

/*** iterator ***/
deepfw::xml::node::iterator::iterator() : ctx_(nullptr)
{
}

deepfw::xml::node::iterator::iterator(const deepfw::xml::node::iterator &other) : ctx_(other.ctx_)
{
    this->ctx_->get_iterator_handler().copy_construct(this->storage_, other.storage_);
}

deepfw::xml::node::iterator::~iterator()
{
    if(this->ctx_ != nullptr)
        this->ctx_->get_iterator_handler().destruct(this->storage_);
}

deepfw::xml::node::iterator &deepfw::xml::node::iterator::operator++()
{
    this->ctx_->get_iterator_handler().to_next(this->storage_);
    return *this;
}

deepfw::xml::node::iterator deepfw::xml::node::iterator::operator++(int)
{
    deepfw::xml::node::iterator it(*this);

    ++(*this);

    return it;
}

deepfw::xml::node::iterator &deepfw::xml::node::iterator::operator--()
{
    this->ctx_->get_iterator_handler().to_previous(this->storage_);
    return *this;
}

deepfw::xml::node::iterator deepfw::xml::node::iterator::operator--(int)
{
    deepfw::xml::node::iterator it(*this);

    --(*this);

    return it;
}

deepfw::xml::node::iterator &deepfw::xml::node::iterator::operator=(const deepfw::xml::node::iterator &other)
{
    if(this->ctx_ != nullptr && other.ctx_ != nullptr) {
        this->ctx_->get_iterator_handler().copy_assign(this->storage_, other.storage_);
    } else if(this->ctx_ == nullptr) {
        if(other.ctx_ != nullptr) {
            this->ctx_ = other.ctx_;
            this->ctx_->get_iterator_handler().copy_construct(this->storage_, other.storage_);
        }
    } else /* if(other.ctx_ == nullptr) */ {
        if(this->ctx_ != nullptr) {
            this->ctx_->get_iterator_handler().destruct(this->storage_);
            this->ctx_ = nullptr;
        }
    }

    return *this;
}

deepfw::xml::node::iterator::reference deepfw::xml::node::iterator::operator*() const
{
    deepfw::xml::detail::node_storage node_storage;

    this->ctx_->get_iterator_handler().get_node(node_storage, this->storage_);

    return deepfw::xml::node_ref<deepfw::xml::node>(node_storage, *this->ctx_);
}

deepfw::xml::node::iterator::iterator(deepfw::xml::detail::backend_context &c, deepfw::xml::detail::node_iterator_storage &s)
    : ctx_(&c)
{
    this->ctx_->get_iterator_handler().copy_construct(this->storage_, s);
}

/*** const_iterator ***/
deepfw::xml::node::const_iterator::const_iterator()
{
}

deepfw::xml::node::const_iterator::const_iterator(const deepfw::xml::node::iterator &i) : it_(i)
{
}

deepfw::xml::node::const_iterator::const_iterator(const deepfw::xml::node::const_iterator &other) : it_(other.it_)
{
}

deepfw::xml::node::const_iterator::~const_iterator()
{
}

deepfw::xml::node::const_iterator &deepfw::xml::node::const_iterator::operator++()
{
    ++this->it_;
    return *this;
}

deepfw::xml::node::const_iterator deepfw::xml::node::const_iterator::operator++(int)
{
    return this->it_++;
}

deepfw::xml::node::const_iterator &deepfw::xml::node::const_iterator::operator--()
{
    --this->it_;
    return *this;
}

deepfw::xml::node::const_iterator deepfw::xml::node::const_iterator::operator--(int)
{
    return this->it_--;
}

deepfw::xml::node::const_iterator &deepfw::xml::node::const_iterator::operator=(const deepfw::xml::node::iterator &i)
{
    this->it_ = i;
    return *this;
}

deepfw::xml::node::const_iterator &deepfw::xml::node::const_iterator::operator=(const deepfw::xml::node::const_iterator &other)
{
    this->it_ = other.it_;
    return *this;
}

deepfw::xml::node::const_iterator::reference deepfw::xml::node::const_iterator::operator*() const
{
    return *this->it_;
}

deepfw::xml::node::const_iterator::const_iterator(deepfw::xml::detail::backend_context &c, deepfw::xml::detail::node_iterator_storage &s)
    : it_(c, s)
{
}

/*** operators ***/
bool deepfw::xml::operator==(const deepfw::xml::node::iterator &a, const deepfw::xml::node::iterator &b)
{
    if(a.ctx_ != b.ctx_)
        return false;
    else if(a.ctx_ == nullptr)
        return true;

    return a.ctx_->get_iterator_handler().is_equals(a.storage_, b.storage_);
}

bool deepfw::xml::operator==(const deepfw::xml::node::iterator &a, const deepfw::xml::node::const_iterator &b)
{
    return a == b.it_;
}

bool deepfw::xml::operator==(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::iterator &b)
{
    return a.it_ == b;
}

bool deepfw::xml::operator==(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::const_iterator &b)
{
    return a.it_ == b.it_;
}

bool deepfw::xml::operator!=(const deepfw::xml::node::iterator &a, const deepfw::xml::node::iterator &b)
{
    return !(a == b);
}

bool deepfw::xml::operator!=(const deepfw::xml::node::iterator &a, const deepfw::xml::node::const_iterator &b)
{
    return !(a == b);
}

bool deepfw::xml::operator!=(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::iterator &b)
{
    return !(a == b);
}

bool deepfw::xml::operator!=(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::const_iterator &b)
{
    return !(a == b);
}
