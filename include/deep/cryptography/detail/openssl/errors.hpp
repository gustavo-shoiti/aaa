#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED

#include "deep/cryptography/config.hpp"
#include "deep/core/result/status.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN errors : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<errors, 1> generic{};

    ~errors();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_generic(const std::unordered_map<std::string, std::string> &arguments) noexcept;

private:
    friend deep::core::result::status_item;
    static errors &instance() noexcept;
};

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED */
