#ifndef DEEP_JSON_DOCUMENT_HPP_INCLUDED
#define DEEP_JSON_DOCUMENT_HPP_INCLUDED

#include "deep/json/config.hpp"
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
    document();
    document(document &&other);
    document(const document &other);
    ~document();

    document(const deep::json::value &value);

    deep::json::value get_value() const;
    void set_value(const deep::json::value &value);

    static document load(const deep::core::byte_array &data, deep::core::result::stack &rs);
    static deep::core::byte_array save(const document &doc, deep::core::result::stack &rs);

    document &operator=(const document &other);
    document &operator=(document &&other);

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DOCUMENT_HPP_INCLUDED */
