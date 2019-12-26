#ifndef DEEP_JSON_DOCUMENT_HPP_INCLUDED
#define DEEP_JSON_DOCUMENT_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/value.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/result/stack.hpp"
#include "deep/core/byte_array.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_JSON_VISIBILITY_CLASS document
{
public:
    struct pimpl_allocator_type;

    document() noexcept;
    document(document &&other) noexcept;
    document(const document &other);
    explicit document(deep::json::value &&v);
    explicit document(const deep::json::value &v);
    ~document();

    void swap(document &other) noexcept;

    deep::json::value get_value() const;
    void set_value(deep::json::value &&v);
    void set_value(const deep::json::value &v);

    static document load(const deep::core::byte_array &data, deep::core::result::stack &rs);
    static deep::core::byte_array save(const document &doc, deep::core::result::stack &rs);

    document &operator=(document &&other) noexcept;
    document &operator=(const document &other);

private:
    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline void swap(deep::json::document &a, deep::json::document &b) noexcept {
        a.swap(b);
    }

    deep::core::pimpl::storage<document> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DOCUMENT_HPP_INCLUDED */
