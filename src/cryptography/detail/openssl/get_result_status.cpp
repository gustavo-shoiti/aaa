#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"

#include "deepfw/cryptography/result_status_code/certificado.hpp"
#include "deepfw/cryptography/detail/openssl/errors.hpp"
#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/utility.hpp"

namespace  {

/* para cada library que será identificado os erros, deve ser criado */
/* uma função na forma 'result_status_from_lib_<name>' */
deepfw::core::result_status result_status_from_lib_pkcs12(int err_reason)
{
    if(err_reason == PKCS12_R_MAC_VERIFY_FAILURE)
        return deepfw::core::result_status{deepfw::cryptography::result_status_code::certificado::senha_invalida};

    else if(err_reason == PKCS12_R_CONTENT_TYPE_NOT_DATA)
        return deepfw::core::result_status{deepfw::cryptography::result_status_code::certificado::invalido};

    return deepfw::core::result_status{deepfw::cryptography::detail::openssl::errors::generic};
}

deepfw::core::result_status result_status_from_lib_asn1(int err_reason)
{
    if(err_reason == ERR_R_NESTED_ASN1_ERROR ||
       err_reason == ASN1_R_WRONG_TAG)
        return deepfw::core::result_status{deepfw::cryptography::result_status_code::certificado::invalido};

    return deepfw::core::result_status{deepfw::cryptography::detail::openssl::errors::generic};
}

}

deepfw::core::result_status deepfw::cryptography::detail::openssl::get_result_status()
{
    deepfw::core::result_status rs;

    int flags, line;
    const char *data, *file;
    unsigned long error_code = deepfw::cryptography::detail::openssl::get_functions()->ERR_get_error_line_data(&file, &line, &data, &flags);

    /* para visualizar os possiveis erros consulte: */
    /* x509:   https://github.com/openssl/openssl/blob/master/include/openssl/x509err.h */
    /* pkcs12: https://github.com/openssl/openssl/blob/master/crypto/pkcs12/pk12err.c */

    if(error_code != 0) {

        unsigned int number = 1;
        rs = deepfw::cryptography::detail::openssl::errors::generic;
        std::unordered_map<std::string, std::string> arguments;

        while (error_code)
        {
            char buffer[512];
            deepfw::cryptography::detail::openssl::get_functions()->ERR_error_string_n(error_code, buffer, 512);

            const std::string str_number = deepfw::core::integral_to_string(number);
            arguments["openssl-file#"   + str_number] = file;
            arguments["openssl-line#"   + str_number] = deepfw::core::integral_to_string(deepfw::core::adjust_integral<unsigned int>(line));
            arguments["openssl-string#" + str_number] = buffer;

            if (data && (flags & ERR_TXT_STRING))
                arguments["openssl-error-data#" + str_number] = data;

            /* Como este código trata apenas alguns erros da openssl */
            /* foi descidido que será informado para o result_status */
            /* as informações dos erros, até que seja encontrado um  */
            /* erro que seja conhecido, informando o erro específico */
            /* ao result_status e continuando enquanto houver erros  */

            if(rs == deepfw::cryptography::detail::openssl::errors::generic) {
                /* caso seja necesserário saber a função que ocasionou o erro */
                /* basta expandir a macro ERR_GET_FUNC(error_code) */

                int err_library = ERR_GET_LIB(error_code);
                int err_reason = ERR_GET_REASON(error_code);

                if(err_library == ERR_LIB_PKCS12) {
                    rs = result_status_from_lib_pkcs12(err_reason);
                } else if(err_library == ERR_LIB_ASN1) {
                    rs = result_status_from_lib_asn1(err_reason);
                }
            }

            error_code = deepfw::cryptography::detail::openssl::get_functions()->ERR_get_error_line_data(&file, &line, &data, &flags);
            number++;
        }

        rs.set_arguments(arguments);
    }

    return rs;
}
