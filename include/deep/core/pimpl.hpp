#ifndef DEEP_CORE_PIMPL_HPP_INCLUDED
#define DEEP_CORE_PIMPL_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/old_pimpl.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/utility.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace pimpl {

template <typename PublicType>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage
{
    storage() noexcept = default;
    storage(storage &&) = delete;
    storage(const storage &) = delete;
    ~storage() noexcept = default;

    storage &operator=(storage &&) = delete;
    storage &operator=(const storage &) = delete;

    struct {
        alignas(void *) unsigned char data_[sizeof(void *)];
    } s_;
};

namespace detail {

template <typename T>
using has_private_type_t = typename T::private_type;

template <typename T, typename... Args>
using has_get_storage_member_function_t = decltype(T::get_storage(std::declval<Args>()...));

template <typename T>
struct is_default_pimpl_storage_impl : std::false_type {};

template <typename T>
struct is_default_pimpl_storage_impl<deep::core::pimpl::storage<T>> : std::true_type {};

template <typename T>
struct is_default_pimpl_storage : deep::core::pimpl::detail::is_default_pimpl_storage_impl<std::remove_cv_t<T>> {};

template <typename PublicType, typename Allocator>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE allocator_traits_common
{
protected:
    using public_type    = PublicType;
    using allocator_type = Allocator;

public:
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static decltype(auto) make(Args &&... a) noexcept(noexcept(allocator_traits_common::allocator_type::make(std::forward<Args>(a)...)))
    {
        static_assert(std::is_same<
                          allocator_traits_common::public_type,
                          deep::core::remove_cvref_t<decltype(allocator_traits_common::allocator_type::make(std::forward<Args>(a)...))>
                      >::value, "The 'make' function shall return an object of the \"public type\"");

        return allocator_traits_common::allocator_type::make(std::forward<Args>(a)...);
    }
};

template <
    typename PublicType,
    typename Allocator,
    bool HasPrivateType = deep::core::is_detected<deep::core::pimpl::detail::has_private_type_t, Allocator>::value,
    bool HasGetStorageFunction = deep::core::is_detected<deep::core::pimpl::detail::has_get_storage_member_function_t, Allocator, PublicType *>::value
> class allocator_traits;

template <typename PublicType, typename Allocator>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE allocator_traits<PublicType, Allocator, true, true>
    : public deep::core::pimpl::detail::allocator_traits_common<PublicType, Allocator>
{
    using base_type      = deep::core::pimpl::detail::allocator_traits_common<PublicType, Allocator>;
    using public_type    = typename base_type::public_type;
    using allocator_type = typename base_type::allocator_type;
    using private_type   = typename Allocator::private_type;
    using storage_type   = deep::core::detected_t<deep::core::pimpl::detail::has_get_storage_member_function_t, Allocator, PublicType *>;

    static_assert(deep::core::pimpl::detail::is_default_pimpl_storage<
                      std::remove_reference_t<allocator_traits::storage_type>
                  >::value && std::is_reference<allocator_traits::storage_type>::value, "In order to use the default pimpl allocator the 'get_storage' funcion must return a reference to deep::core::pimpl::storage");

public:
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static std::enable_if_t<
                                                       std::is_constructible<allocator_traits::private_type, Args...>::value,
                                                       allocator_traits::private_type &
                                                   > construct(allocator_traits::public_type *p, Args &&... a) noexcept(std::is_nothrow_constructible<allocator_traits::private_type, Args...>::value)
    {
        static_assert(sizeof(allocator_traits::private_type) <= sizeof(decltype(allocator_traits::allocator_type::get_storage(p).s_)), "The size of the private type is greater than the supported by the storage");
        static_assert(alignof(allocator_traits::private_type) <= alignof(decltype(allocator_traits::allocator_type::get_storage(p).s_)), "The alignment of the private type is stricter than the supported by the storage");

        auto ptr = new (static_cast<void *>(&allocator_traits::allocator_type::get_storage(p).s_)) allocator_traits::private_type(std::forward<Args>(a)...);

        return *ptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static void destruct(allocator_traits::public_type *p) noexcept(std::is_nothrow_destructible<allocator_traits::private_type>::value)
    {
        using PType = allocator_traits::private_type;

        reinterpret_cast<PType *>(&allocator_traits::allocator_type::get_storage(p).s_)->~PType();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static allocator_traits::private_type &get(allocator_traits::public_type *p) noexcept
    {
        return *reinterpret_cast<allocator_traits::private_type *>(&allocator_traits::allocator_type::get_storage(p).s_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static const allocator_traits::private_type &get(const allocator_traits::public_type *p) noexcept
    {
        return *reinterpret_cast<const allocator_traits::private_type *>(&allocator_traits::allocator_type::get_storage(p).s_);
    }
};

template <typename PublicType, typename Allocator>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE allocator_traits<PublicType, Allocator, false, false>
    : public deep::core::pimpl::detail::allocator_traits_common<PublicType, Allocator>
{
    using base_type      = deep::core::pimpl::detail::allocator_traits_common<PublicType, Allocator>;
    using public_type    = typename base_type::public_type;
    using allocator_type = typename base_type::allocator_type;

public:
    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr static decltype(auto) construct(allocator_traits::public_type *p, Args &&... a) noexcept(noexcept(allocator_traits::allocator_type::construct(p, std::forward<Args>(a)...)))
    {
        return allocator_traits::allocator_type::construct(p, std::forward<Args>(a)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr static void destruct(allocator_traits::public_type *p) noexcept(noexcept(allocator_traits::allocator_type::destruct(p)))
    {
        allocator_traits::allocator_type::destruct(p);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static decltype(auto) get(allocator_traits::public_type *p) noexcept(noexcept(allocator_traits::allocator_type::get(p)))
    {
        return allocator_traits::allocator_type::get(p);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static decltype(auto) get(const allocator_traits::public_type *p) noexcept(noexcept(allocator_traits::allocator_type::get(p)))
    {
        return allocator_traits::allocator_type::get(p);
    }
};

} /* detail */

template <
    typename PublicType,
    typename... Args,
    typename Allocator = typename deep::core::remove_cvref_t<PublicType>::pimpl_allocator_type,
    typename AllocatorTraits = deep::core::pimpl::detail::allocator_traits<deep::core::remove_cvref_t<PublicType>, Allocator>
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline decltype(auto) construct_on(PublicType *p, Args &&... a) noexcept(noexcept(AllocatorTraits::construct(p, std::forward<Args>(a)...)))
{
    return AllocatorTraits::construct(p, std::forward<Args>(a)...);
}

template <
    typename PublicType,
    typename Allocator = typename deep::core::remove_cvref_t<PublicType>::pimpl_allocator_type,
    typename AllocatorTraits = deep::core::pimpl::detail::allocator_traits<deep::core::remove_cvref_t<PublicType>, Allocator>
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline void destruct_on(PublicType *p) noexcept(noexcept(AllocatorTraits::destruct(p)))
{
    return AllocatorTraits::destruct(p);
}

template <
    typename PublicType,
    typename Allocator = typename deep::core::remove_cvref_t<PublicType>::pimpl_allocator_type,
    typename AllocatorTraits = deep::core::pimpl::detail::allocator_traits<deep::core::remove_cvref_t<PublicType>, Allocator>
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline decltype(auto) get(PublicType *p) noexcept(noexcept(AllocatorTraits::get(p)))
{
    return AllocatorTraits::get(p);
}

template <
    typename PublicType,
    typename Allocator = typename deep::core::remove_cvref_t<PublicType>::pimpl_allocator_type,
    typename AllocatorTraits = deep::core::pimpl::detail::allocator_traits<deep::core::remove_cvref_t<PublicType>, Allocator>
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline decltype(auto) get(const PublicType *p) noexcept(noexcept(AllocatorTraits::get(p)))
{
    return AllocatorTraits::get(p);
}

template <
    typename PublicType,
    typename... Args,
    typename Allocator = typename PublicType::pimpl_allocator_type,
    typename AllocatorTraits = deep::core::pimpl::detail::allocator_traits<PublicType, Allocator>
> DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline decltype(auto) make(Args &&... a) noexcept(noexcept(AllocatorTraits::make(std::forward<Args>(a)...)))
{
    return AllocatorTraits::make(std::forward<Args>(a)...);
}

} /* pimpl */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_PIMPL_HPP_INCLUDED */
