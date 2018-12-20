#include "deep/cryptography/xml/result_status_code/signer.hpp"
#include "deep/core/show_message_and_exit.hpp"

deep::cryptography::xml::result_status_code::signer::~signer()
{
}

deep::cryptography::xml::result_status_code::signer &deep::cryptography::xml::result_status_code::signer::instance() noexcept
{
    static deep::cryptography::xml::result_status_code::signer p;
    return p;
}

const char * deep::cryptography::xml::result_status_code::signer::get_name() const noexcept
{
    return "deepbase-cryptography-xml-signer";
}

const char * deep::cryptography::xml::result_status_code::signer::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::cryptography::xml::result_status_code::signer::element_not_found.get_value():
        return "Elemento do xml não foi encontrado";
    case deep::cryptography::xml::result_status_code::signer::attribute_not_found.get_value():
        return "Atributo do xml não foi encontrado";
    case deep::cryptography::xml::result_status_code::signer::invalid_attribute.get_value():
        return "O valor do atributo está inválido";
    case deep::cryptography::xml::result_status_code::signer::referenced_element_not_found.get_value():
        return "O elemento de referência para a assinatura não foi encontrado";
    case deep::cryptography::xml::result_status_code::signer::no_reference_found.get_value():
        return "Nenhuma referência registrada para a assinatura do xml";
    case deep::cryptography::xml::result_status_code::signer::empty_document.get_value():
        return "O documento a ser assinado está vazio";
    }

    this->item_not_found();
}

deep::core::result::category::id_value deep::cryptography::xml::result_status_code::signer::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::result::category::id_value>(&p);
}

deep::core::result::status_item deep::cryptography::xml::result_status_code::signer::create_element_not_found(const std::string &element_name) noexcept
{
    deep::core::result::status_item item(deep::cryptography::xml::result_status_code::signer::element_not_found);
    item.set_argument("element-name", element_name);
    return item;
}

deep::core::result::status_item deep::cryptography::xml::result_status_code::signer::create_attribute_not_found(const std::string &attribute_name, const deep::xml::element &element) noexcept
{
    deep::core::result::status_item item(deep::cryptography::xml::result_status_code::signer::attribute_not_found);
    item.set_argument("attribute-name", attribute_name);
    item.set_argument("element-name", element.get_name());
    return item;
}

deep::core::result::status_item deep::cryptography::xml::result_status_code::signer::create_invalid_attribute(const deep::xml::attribute &attribute) noexcept
{
    deep::core::result::status_item item(deep::cryptography::xml::result_status_code::signer::invalid_attribute);
    item.set_argument("attribute-name", attribute.get_name());
    item.set_argument("attribute-value", attribute.get_value());
    return item;
}

deep::core::result::status_item deep::cryptography::xml::result_status_code::signer::create_referenced_element_not_found(const std::string &element_name) noexcept
{
    deep::core::result::status_item item(deep::cryptography::xml::result_status_code::signer::referenced_element_not_found);
    item.set_argument("element-name", element_name);
    return item;
}

deep::core::result::status_item deep::cryptography::xml::result_status_code::signer::create_no_reference_found() noexcept
{
    return deep::core::result::status_item(deep::cryptography::xml::result_status_code::signer::no_reference_found);
}

deep::core::result::status_item deep::cryptography::xml::result_status_code::signer::create_empty_document() noexcept
{
    return deep::core::result::status_item(deep::cryptography::xml::result_status_code::signer::empty_document);
}
