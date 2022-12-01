#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED

#include "deep/cryptography/config.h"

#include "deep/core/result/stack.hpp"

#include <unordered_map>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN errors : public deep::core::result::category
{
public:
    using generic_t = deep::core::result::code<errors, 1>;

    ~errors() override;

    const char *get_name() const noexcept override;
    const char *get_message(int value) const noexcept override;

    void create(deep::core::result::stack::item &i, errors::generic_t) const;
    void create(deep::core::result::stack::item &i, errors::generic_t, const std::unordered_map<std::string, std::string> &arguments) const;

    static const errors &instance() noexcept;
};

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED */
