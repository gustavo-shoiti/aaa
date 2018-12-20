#ifndef DEEP_CORE_INTEGRALCONVERSIONERROR_HPP_INCLUDED
#define DEEP_CORE_INTEGRALCONVERSIONERROR_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/result/status.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_CLASS integral_conversion_error : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<integral_conversion_error, 1> overflow{};
    static constexpr deep::core::result::status_code<integral_conversion_error, 2> valor_invalido{};

    ~integral_conversion_error();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_overflow() noexcept;
    static deep::core::result::status_item create_valor_invalido(const std::string &value) noexcept;

private:
    friend deep::core::result::status_item;
    static integral_conversion_error &instance() noexcept;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_INTEGRALCONVERSIONERROR_HPP_INCLUDED */
