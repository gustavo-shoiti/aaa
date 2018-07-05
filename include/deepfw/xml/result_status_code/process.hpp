#ifndef __DEEP_XML_RESULT_STATUS_CODE_PROCESS_HPP_INCLUDED
#define __DEEP_XML_RESULT_STATUS_CODE_PROCESS_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/core/result_category.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace result_status_code {

enum class process : int {
    erro_ao_ler_xml,
    erro_ao_escrever_xml,
    erro_ao_canonicalizar,
    erro_ao_executar_xpath /* para uma futura implementação do xpath */
};

DEEP_XMLLIBRARY_PUBLIC const deepfw::core::result_category &get_result_enum_category(deep::xml::result_status_code::process e) noexcept;

} /* result_status_code */
DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_RESULT_STATUS_CODE_PROCESS_HPP_INCLUDED */
