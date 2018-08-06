#include "deepfw/xml/document.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/status_code.hpp"
#include "deepfw/xml/detail/load_document.hpp"
#include "deepfw/xml/detail/save_document.hpp"

#include "deepfw/core/optional.hpp"

struct DEEP_XMLLIBRARY_PRIVATE deep::xml::document::data {
    /*
    * Quando o suporte a comments, PI e/ou DOCTYPE por adicionado, o root element vai
    * vai passar a ser armazenado em uma lista juntamente com os novos tipos (algo
    * parecido com o que acontece com os child nodes do elemento).
    */
    deepfw::core::optional<deep::xml::element> root_element_;
};

deep::xml::document::document() = default;
deep::xml::document::document(deep::xml::document &&) = default;
deep::xml::document::document(const deep::xml::document &) = default;
deep::xml::document::~document() = default;

deep::xml::element *deep::xml::document::get_root_element()
{
    if(this->impl_->root_element_.has_value())
        return &this->impl_->root_element_.value();

    return nullptr;
}

const deep::xml::element *deep::xml::document::get_root_element() const
{
    if(this->impl_->root_element_.has_value())
        return &this->impl_->root_element_.value();

    return nullptr;
}

std::string deep::xml::document::get_enconding() const
{
    return "UTF-8";
}

deep::xml::element *deep::xml::document::append_node(deep::xml::element &&e, deepfw::core::result_status &rs)
{
    if(this->impl_->root_element_.has_value()) {
        rs = deep::xml::status_code::root_element_already_exists;
        return nullptr;
    }

    this->impl_->root_element_ = std::move(e);

    return this->get_root_element();
}

deep::xml::element *deep::xml::document::append_node(const deep::xml::element &e, deepfw::core::result_status &rs)
{
    if(this->impl_->root_element_.has_value()) {
        rs = deep::xml::status_code::root_element_already_exists;
        return nullptr;
    }

    this->impl_->root_element_ = e;

    return this->get_root_element();
}

deep::xml::document &deep::xml::document::operator=(deep::xml::document &&) = default;
deep::xml::document &deep::xml::document::operator=(const deep::xml::document &) = default;

deep::xml::document deep::xml::document::load(const deepfw::core::byte_array &bytes, deepfw::core::result_status &rs)
{
    return deep::xml::detail::load_document(bytes, rs);
}

deepfw::core::byte_array deep::xml::document::save(const deep::xml::document &doc, deepfw::core::result_status &rs)
{
    return deep::xml::detail::save_document(doc, rs);
}
