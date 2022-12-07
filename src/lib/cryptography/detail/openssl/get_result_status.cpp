#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"

#include "deep/cryptography/result_category.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"
#include "deep/core/text_formatter.hpp"

#include <algorithm>

namespace  {

/* para cada library que será identificado os erros, deve ser criado */
/* uma função na forma 'push_result_item_from_lib_<name>' */
void push_result_item_from_lib_pkcs12(deep::core::result::stack &rs_ref, int err_reason)
{
    switch(err_reason) {
    case PKCS12_R_MAC_VERIFY_FAILURE:
        rs_ref.push(deep::cryptography::certificate_result_code::invalid_password_t());
        break;

    case PKCS12_R_CONTENT_TYPE_NOT_DATA:
        rs_ref.push(deep::cryptography::certificate_result_code::invalid_t());
        break;

    default:
        rs_ref.push(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                        {"description", "invalid_err_reason"},
                        {"err_reason", deep::core::format("{0}", err_reason)},
                        {"openssl-libary", "pkcs12"}
                    });
        break;
    }
}

void push_result_item_from_lib_asn1(deep::core::result::stack &rs_ref, int err_reason)
{
    switch(err_reason) {
    case ERR_R_NESTED_ASN1_ERROR:
    case ASN1_R_WRONG_TAG:
        rs_ref.push(deep::cryptography::certificate_result_code::invalid_t());
        break;

    default:
        rs_ref.push(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                        {"description", "invalid_err_reason"},
                        {"err_reason", deep::core::format("{0}", err_reason)},
                        {"openssl-libary", "asn1"}
                    });
        break;
    }
}

}

deep::core::result::stack deep::cryptography::detail::openssl::get_result_stack()
{
    deep::core::result::stack rs;
    int flags, line;
    const char *data, *file;
#if OPENSSL_VERSION_NUMBER >= 0x30000000L
    const char *function;
    unsigned long error_code = deep::cryptography::detail::openssl::get_functions()->ERR_get_error_all(&file, &line, &function, &data, &flags);
#else
    unsigned long error_code = deep::cryptography::detail::openssl::get_functions()->ERR_get_error_line_data(&file, &line, &data, &flags);
#endif

    /* para visualizar os possiveis erros consulte: */
    /* x509:   https://github.com/openssl/openssl/blob/master/include/openssl/x509err.h */
    /* pkcs12: https://github.com/openssl/openssl/blob/master/crypto/pkcs12/pk12err.c */

    if(error_code != 0) {
        unsigned int number = 1;
        while (error_code)
        {
            /* Como este código trata apenas alguns erros da openssl */
            /* foi descidido que será informado para o result_status */
            /* as informações dos erros, até que seja encontrado um  */
            /* erro que seja conhecido, informando o erro específico */
            /* ao result_status e continuando enquanto houver erros  */

            char buffer[512];
            deep::cryptography::detail::openssl::get_functions()->ERR_error_string_n(error_code, buffer, 512);

            int err_library = ERR_GET_LIB(error_code);
            int err_reason = ERR_GET_REASON(error_code);

            if(err_library == ERR_LIB_PKCS12) {
                push_result_item_from_lib_pkcs12(rs, err_reason);
            } else if(err_library == ERR_LIB_ASN1) {
                push_result_item_from_lib_asn1(rs, err_reason);
            } else {
                rs.push(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{});
            }

            deep::core::result::stack::item &current_item = *rs.begin();

            current_item.set_argument(deep::core::format("openssl-file#{0}", number), file);
            current_item.set_argument(deep::core::format("openssl-line#{0}", number), deep::core::format("{0}", line));
#if OPENSSL_VERSION_NUMBER >= 0x30000000L
            current_item.set_argument(deep::core::format("openssl-function#{0}", number), deep::core::format("{0}", function));
#endif
            current_item.set_argument(deep::core::format("openssl-string#{0}", number), buffer);

            if (data && (flags & ERR_TXT_STRING))
                current_item.set_argument(deep::core::format("openssl-error-data#{0}", number), data);

#if OPENSSL_VERSION_NUMBER >= 0x30000000L
            error_code = deep::cryptography::detail::openssl::get_functions()->ERR_get_error_all(&file, &line, &function, &data, &flags);
#else
            error_code = deep::cryptography::detail::openssl::get_functions()->ERR_get_error_line_data(&file, &line, &data, &flags);
#endif
            number++;
        }
    } else {
        /* Ocorreu de uma função da OpenSSL falhar mas não carregar nenhum erro, de modo que 'error_code = 0'
         * Criou-se este erro padrão para evitar que o problema aconteça
         * Função chamada que falhou: d2i_PKCS12_bio() - passando um BIO vazio (length = 0)
         *   https://github.com/openssl/openssl/blob/79c8dcf3985a7b75eac8e53eb8652728af6c5d3d/crypto/pkcs12/p12_utl.c
         * Onde imagina-se que o erro o ocorreu aqui:
         *   https://github.com/openssl/openssl/blob/openssl-3.0/crypto/asn1/tasn_dec.c
         *   Função: asn1_item_embed_d2i()
         *   Linha: 186
         *   */
        rs.assign(deep::cryptography::detail::openssl::errors::generic_t());
    }

    return rs;
}
