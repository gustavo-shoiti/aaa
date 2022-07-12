#ifndef DEEP_CORE_SCOPEGUARD_HPP_INCLUDED
#define DEEP_CORE_SCOPEGUARD_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/type_traits.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename F>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE scope_guard
{
    static_assert(deep::core::is_invocable<F>::value, "deep::core::is_invocable<F>::value != true");

public:
    template <
        typename Func,
        std::enable_if_t<
            deep::core::conjunction<
                std::is_constructible<F, Func>,
                deep::core::negation<deep::core::is_specialization_of<Func, deep::core::scope_guard>>
            >::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit scope_guard(Func &&f) noexcept(std::is_nothrow_constructible<F, Func>::value)
        : func_(std::forward<Func>(f)),
          active_(true)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS scope_guard(scope_guard &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS scope_guard(const scope_guard &) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~scope_guard() noexcept(deep::core::is_nothrow_invocable<F>::value) {
        (*this)();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void deactivate() noexcept {
        this->active_ = false;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void operator()() noexcept(deep::core::is_nothrow_invocable<F>::value) {
        if(this->active_) {
            this->func_();
            this->deactivate();
        }
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS scope_guard &operator=(scope_guard &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS scope_guard &operator=(const scope_guard &) = default;

private:
    F func_;
    bool active_;
};

template <typename F, std::enable_if_t<deep::core::is_invocable<F>::value, int> = 0>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline auto make_scope_guard(F &&f) noexcept(std::is_nothrow_constructible<
                                                                                           deep::core::scope_guard<deep::core::remove_cvref_t<F>>,
                                                                                           F &&
                                                                                       >::value)
{
    return deep::core::scope_guard<deep::core::remove_cvref_t<F>>(std::forward<F>(f));
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_SCOPEGUARD_HPP_INCLUDED */
