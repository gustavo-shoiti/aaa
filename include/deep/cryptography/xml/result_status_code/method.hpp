#ifndef DEEP_CRYPTOGRAPHY_XML_RESULTSTATUSCODE_METHOD_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_RESULTSTATUSCODE_METHOD_HPP_INCLUDED

#include "deep/cryptography/xml/config.hpp"
#include "deep/core/result/status.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace result_status_code {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS method : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<method, 1> identificador_nao_encontrado{};
    static constexpr deep::core::result::status_code<method, 2> valor_invalido{};
    static constexpr deep::core::result::status_code<method, 3> documento_vazio{};

    ~method();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_identificador_nao_encontrado(const std::string &identifier) noexcept;
    static deep::core::result::status_item create_valor_invalido(const std::string &method_type, const std::string &method_value) noexcept;
    static deep::core::result::status_item create_documento_vazio(const std::string &method_name) noexcept;

private:
    friend deep::core::result::status_item;
    static method &instance() noexcept;
};

} /* result_status_code */
} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_RESULTSTATUSCODE_METHOD_HPP_INCLUDED */
