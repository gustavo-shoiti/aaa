#ifndef __DEEP_CRYPTOGRAPHY_XML_DETAIL_VALUE_OF_ATTRIBUTE_IN_LIST_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_DETAIL_VALUE_OF_ATTRIBUTE_IN_LIST_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"

#include "deepfw/xml/attribute_list.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {

std::string get_value_of_attribute_impl(const deep::xml::attribute_list &attributes, const std::string &name);
void set_value_to_attribute_impl(deep::xml::attribute_list &attributes, const std::string &name, const std::string &value);

} /* detail */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_DETAIL_VALUE_OF_ATTRIBUTE_IN_LIST_HPP_INCLUDED */
