#ifndef DEEP_JSON_DOCUMENT_HPP_INCLUDED
#define DEEP_JSON_DOCUMENT_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/json/value.hpp"

#include "deep/core/pimpl_ptr.hpp"
#include "deep/core/result/stack.hpp"
#include "deep/core/byte_array.hpp"
#include "deep/core/utility.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_JSON_VISIBILITY_CLASS document
{
public:
    document() noexcept;
    document(document &&other) noexcept;
    document(const document &other);
    document(deep::json::value &&v);
    document(const deep::json::value &v);
    ~document();

    void swap(document &other) noexcept;

    deep::json::value get_value() const;
    void set_value(const deep::json::value &value);

    static document load(const deep::core::byte_array &data, deep::core::result::stack &rs);
    static deep::core::byte_array save(const document &doc, deep::core::result::stack &rs);

    document &operator=(document &&other) noexcept;
    document &operator=(const document &other);
    document &operator=(deep::json::value &&v);
    document &operator=(const deep::json::value &v);

private:
    struct data;
    deep::core::pimpl_ptr<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

namespace std {

inline void swap(deep::json::document &a, deep::json::document &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_JSON_DOCUMENT_HPP_INCLUDED */
