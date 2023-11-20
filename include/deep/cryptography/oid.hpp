#ifndef DEEP_CRYPTOGRAPHY_OID_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_OID_HPP_INCLUDED

#include "deep/cryptography/config.h"

#include "deep/core/string_view.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS oid {
public:
    constexpr explicit oid(deep::core::string_view id) noexcept : id_{id} { }

    deep::core::string_view get_id() const;

    bool operator<(const oid &other) const noexcept;
    bool operator==(const oid &other) const noexcept;
    bool operator!=(const oid &other) const noexcept;

private:
    deep::core::string_view id_;
};

/* Subject name */
static constexpr oid oid_common_name{"2.5.4.3"};
static constexpr oid oid_country_name{"2.5.4.6"};
static constexpr oid oid_organization_name{"2.5.4.10"};
static constexpr oid oid_organization_unit_name{"2.5.4.11"};

/* Subject alternative name */
static constexpr oid oid_nome_pj{"2.16.76.1.3.2"};
static constexpr oid oid_cnpj{"2.16.76.1.3.3"};
static constexpr oid oid_dados_pj{"2.16.76.1.3.4"};
static constexpr oid oid_cei_pj{"2.16.76.1.3.7"};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_OID_HPP_INCLUDED */
