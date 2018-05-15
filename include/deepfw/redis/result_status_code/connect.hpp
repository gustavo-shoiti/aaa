#ifndef __DEEPFW_REDIS_RESULT_STATUS_CODE_HPP_INCLUDED
#define __DEEPFW_REDIS_RESULT_STATUS_CODE_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/redis/detail/config.hpp"

#include "deepfw/core/result_category.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {
namespace result_status_code {

enum class connect {
    erro_ao_conectar,
    erro_ao_alocar,
    nao_conectado
};

DEEPFW_REDISLIBRARY_PUBLIC const deepfw::core::result_category &get_result_enum_category(deepfw::redis::result_status_code::connect e) noexcept;

} /* result_status_code */
} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_RESULT_STATUS_CODE_HPP_INCLUDED */
