#ifndef DEEP_JSON_DETAIL_VALUEIMPL_HPP_INCLUDED
#define DEEP_JSON_DETAIL_VALUEIMPL_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl_ptr.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

/*
* O null não está na lista porque ele não possui nenhum dado, então
* foram feitas otimizações para eliminar a alocação de memória nesse caso.
*/
enum class value_type {
    array,
    boolean,
    number,
    object,
    string
};

class DEEPBASE_JSON_VISIBILITY_HIDDEN value_impl
{
public:
    virtual ~value_impl() = default;

    virtual deep::json::detail::value_type get_type() const noexcept = 0;
    virtual deep::core::pimpl_ptr<value_impl> copy_to_pimpl_of_base() const = 0;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DETAIL_VALUEIMPL_HPP_INCLUDED */
