#include "deep/xml/document.hpp"
#include "deep/xml/element.hpp"
#include "deep/xml/result_category.hpp"
#include "deep/xml/detail/load_document.hpp"
#include "deep/xml/detail/save_document.hpp"

#include "deep/core/optional.hpp"
#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_XML_VISIBILITY_HIDDEN document_data {
    /*
    * Quando o suporte a comments, PI e/ou DOCTYPE por adicionado, o root element vai
    * vai passar a ser armazenado em uma lista juntamente com os novos tipos (algo
    * parecido com o que acontece com os child nodes do elemento).
    */
   
    document_data() = default;
    ~document_data() = default;
    document_data(document_data &&other) = default;
    document_data(const document_data &other) = default;
   
    deep::core::optional<deep::xml::element> root_element_;
};

}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::document::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<document_data *>;

    static auto &get_storage(deep::xml::document *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::xml::document *i) noexcept {
        return i->impl_;
    }
};

deep::xml::document::document()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::xml::document::document(deep::xml::document &&other)
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::xml::document::document(const deep::xml::document &other)
    : document()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new document_data(*p_other.get());
    }
}

deep::xml::document::~document()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

deep::xml::element *deep::xml::document::get_root_element()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->root_element_.has_value())
        return &p->root_element_.value();

    return nullptr;
}

const deep::xml::element *deep::xml::document::get_root_element() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->root_element_.has_value())
        return &p->root_element_.value();

    return nullptr;
}

std::string deep::xml::document::get_enconding() const
{
    return "UTF-8";
}

deep::xml::element *deep::xml::document::append_node(deep::xml::element &&e, deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->root_element_.has_value()) {
        rs.assign(deep::xml::tree_result_code::root_element_already_exists_t());
        return nullptr;
    }

    p->root_element_ = std::move(e);

    return this->get_root_element();
}

deep::xml::element *deep::xml::document::append_node(const deep::xml::element &e, deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    if(p->root_element_.has_value()) {
        rs.assign(deep::xml::tree_result_code::root_element_already_exists_t());
        return nullptr;
    }

    p->root_element_ = e;

    return this->get_root_element();
}

deep::xml::document deep::xml::document::load(const deep::core::byte_array &bytes, deep::core::result::stack &rs)
{
    return deep::xml::detail::load_document(bytes, rs);
}

deep::core::byte_array deep::xml::document::save(const deep::xml::document &doc, deep::core::result::stack &rs)
{
    return deep::xml::detail::save_document(doc, rs);
}

deep::xml::document &deep::xml::document::operator=(deep::xml::document &&other)
{
    deep::xml::document(std::move(other)).swap(*this);
    return *this;
}

deep::xml::document &deep::xml::document::operator=(const deep::xml::document &other)
{
    deep::xml::document(other).swap(*this);
    return *this;
}

void deep::xml::document::swap(deep::xml::document &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
