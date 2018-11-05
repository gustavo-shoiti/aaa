#ifndef DEEP_XML_DETAIL_ATTRIBUTEDATA_HPP_INCLUDED
#define DEEP_XML_DETAIL_ATTRIBUTEDATA_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class namespace_id;

namespace detail {

struct DEEPBASE_XML_VISIBILITY_HIDDEN attribute_data
{
    attribute_data(const std::string &name, const std::string &value)
        : name_(name),
          value_(value),
          namespace_(nullptr)
    {
    }

    attribute_data(attribute_data &&) = delete;
    attribute_data(const attribute_data &) = delete;
    attribute_data() = default;

    attribute_data &operator=(attribute_data &&) = delete;
    attribute_data &operator=(const attribute_data &) = delete;

    std::string name_;
    std::string value_;
    deep::xml::namespace_id *namespace_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DETAIL_ATTRIBUTEDATA_HPP_INCLUDED */
