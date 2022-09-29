#ifndef DEEP_CRYPTOGRAPHY_RESULTCATEGORY_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_RESULTCATEGORY_HPP_INCLUDED

#include "deep/cryptography/config.h"

#include "deep/core/result/stack.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class certificate_result_category;
class cipher_result_category;

namespace certificate_result_code {

using invalid_t          = deep::core::result::code<deep::cryptography::certificate_result_category, 1>;
using invalid_password_t = deep::core::result::code<deep::cryptography::certificate_result_category, 2>;
using invalid_datetime_t = deep::core::result::code<deep::cryptography::certificate_result_category, 3>;

} /* certificate_result_code */

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS certificate_result_category : public deep::core::result::category
{
public:
    ~certificate_result_category() override;

    const char *get_name() const noexcept override;
    const char *get_message(int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::cryptography::certificate_result_code::invalid_t) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::certificate_result_code::invalid_password_t) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::certificate_result_code::invalid_datetime_t, const std::string &datetime) const;

    static const certificate_result_category &instance() noexcept;
};

/* =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=- */
namespace cipher_result_code {

using invalid_key_length_t = deep::core::result::code<deep::cryptography::cipher_result_category, 1>;
using invalid_iv_length_t = deep::core::result::code<deep::cryptography::cipher_result_category, 2>;
using invalid_object_allocation_t = deep::core::result::code<deep::cryptography::cipher_result_category, 3>;

} /* cipher_result_code */

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS cipher_result_category : public deep::core::result::category
{
public:
    ~cipher_result_category() override = default;

    const char *get_name() const noexcept override;
    const char *get_message(int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::cryptography::cipher_result_code::invalid_key_length_t) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::cipher_result_code::invalid_iv_length_t) const;
    void create(deep::core::result::stack::item &i, deep::cryptography::cipher_result_code::invalid_object_allocation_t) const;

    static const cipher_result_category &instance() noexcept;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_RESULTCATEGORY_HPP_INCLUDED */
