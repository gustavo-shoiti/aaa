#ifndef __DEEPFW_REDIS_RESULT_STATUS_CODE_REPLY_HPP_INCLUDED
#define __DEEPFW_REDIS_RESULT_STATUS_CODE_REPLY_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/redis/detail/config.hpp"

#include "deepfw/core/result_category.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {
namespace result_status_code {

enum class reply {
    erro_ao_obter_valor,
    erro_ao_inserir_valor,
    erro_ao_remover_valor,
    out_of_range,
    objeto_invalido,
    tipo_invalido,
    erro_interno
};

DEEPFW_REDISLIBRARY_PUBLIC const deepfw::core::result_category &get_result_enum_category(deepfw::redis::result_status_code::reply e) noexcept;

} /* result_status_code */
} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_RESULT_STATUS_CODE_REPLY_HPP_INCLUDED */
