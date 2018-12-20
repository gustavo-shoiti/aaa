#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"

#include "deep/cryptography/result_status_code/certificado.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/integral.hpp"

namespace  {

/* para cada library que será identificado os erros, deve ser criado */
/* uma função na forma 'result_status_from_lib_<name>' */
deep::core::result::status_item result_status_from_lib_pkcs12(int err_reason)
{
    if(err_reason == PKCS12_R_MAC_VERIFY_FAILURE)
        return deep::cryptography::result_status_code::certificado::create_invalid_password();

    else if(err_reason == PKCS12_R_CONTENT_TYPE_NOT_DATA)
        return deep::cryptography::result_status_code::certificado::create_invalid();

    return deep::cryptography::detail::openssl::errors::create_generic({{"description", "invalid_err_reason"},
                                                                        {"err_reason", deep::core::integral_to_string(deep::core::adjust_integral<unsigned int>(err_reason))},
                                                                        {"openssl-libary", "pkcs12"}});
}

deep::core::result::status_item result_status_from_lib_asn1(int err_reason)
{
    if(err_reason == ERR_R_NESTED_ASN1_ERROR ||
       err_reason == ASN1_R_WRONG_TAG)
        return deep::cryptography::result_status_code::certificado::create_invalid();

    return deep::cryptography::detail::openssl::errors::create_generic({{"description", "invalid_err_reason"},
                                                                        {"err_reason", deep::core::integral_to_string(deep::core::adjust_integral<unsigned int>(err_reason))},
                                                                        {"openssl-libary", "asn1"}});
}

}

deep::core::result::status deep::cryptography::detail::openssl::get_result_status()
{
    deep::core::result::status rs;
    int flags, line;
    const char *data, *file;
    unsigned long error_code = deep::cryptography::detail::openssl::get_functions()->ERR_get_error_line_data(&file, &line, &data, &flags);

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
            deep::core::result::status_item item;
            deep::cryptography::detail::openssl::get_functions()->ERR_error_string_n(error_code, buffer, 512);
            const std::string str_number = deep::core::integral_to_string(number);

            int err_library = ERR_GET_LIB(error_code);
            int err_reason = ERR_GET_REASON(error_code);

            if(err_library == ERR_LIB_PKCS12) {
                item = result_status_from_lib_pkcs12(err_reason);
            } else if(err_library == ERR_LIB_ASN1) {
                item = result_status_from_lib_asn1(err_reason);
            } else {
                item = deep::cryptography::detail::openssl::errors::create_generic({/**/});
            }

            item.set_argument("openssl-file#"   + str_number, file);
            item.set_argument("openssl-line#"   + str_number, deep::core::integral_to_string(deep::core::adjust_integral<unsigned int>(line)));
            item.set_argument("openssl-string#" + str_number, buffer);

            if (data && (flags & ERR_TXT_STRING))
                item.set_argument("openssl-error-data#" + str_number, data);

            rs.append(item);

            error_code = deep::cryptography::detail::openssl::get_functions()->ERR_get_error_line_data(&file, &line, &data, &flags);
            number++;
        }
    }

    return rs;
}
