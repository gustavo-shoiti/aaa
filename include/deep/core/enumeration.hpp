#ifndef DEEP_CORE_ENUMERATION_HPP_INCLUDED
#define DEEP_CORE_ENUMERATION_HPP_INCLUDED

#include "deep/core/result/status.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace enumeration {

template <typename T> std::enable_if_t<std::is_enum<T>::value, std::string> to_string(T, deep::core::result::status &rs) = delete;
template <typename T> std::enable_if_t<std::is_enum<T>::value, unsigned int> to_number(T, deep::core::result::status &rs) = delete;

template <typename T> std::enable_if_t<std::is_enum<T>::value, T> from_string(const std::string &str, deep::core::result::status &rs) = delete;
template <typename T> std::enable_if_t<std::is_enum<T>::value, T> from_number(unsigned int code, deep::core::result::status &rs) = delete;

} /* enumeration */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_ENUMERATION_HPP_INCLUDED */
