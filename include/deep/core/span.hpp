#ifndef DEEP_CORE_SPAN_HPP_INCLUDED
#define DEEP_CORE_SPAN_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/memory.hpp"
#include "deep/core/type_traits.hpp"

#include <limits>
#include <iterator>
#include <array>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

static constexpr std::size_t dynamic_extent = std::numeric_limits<std::size_t>::max();

namespace detail {
namespace span_impl {

//template <typename T>
//struct is_std_array : std::false_type {};
//
//template <typename T, std::size_t N>
//struct is_std_array<std::array<T, N>> : std::true_type {};

template <typename T, typename = void>
struct supports_reference : std::false_type {};

template <typename T>
struct supports_reference<T, deep::core::void_t<T &>> : std::true_type {};

template <typename T, typename = void>
struct is_dereferenceable_impl : std::false_type {};

template <typename T>
struct is_dereferenceable_impl<T, deep::core::void_t<decltype(*std::declval<T &>())>> : std::true_type
{
};

template <typename T, bool SupportsRefrence = deep::core::detail::span_impl::supports_reference<T>::value>
struct is_dereferenceable_base;

template <typename T>
struct is_dereferenceable_base<T, false> : std::false_type {};

template <typename T>
struct is_dereferenceable_base<T, true> : deep::core::detail::span_impl::is_dereferenceable_impl<T> {};

template <typename T>
struct is_dereferenceable : deep::core::detail::span_impl::is_dereferenceable_base<T> {};

/* equivalent to C++20's std::iter_reference_t */
template <typename T, bool IsDereferenceable = deep::core::detail::span_impl::is_dereferenceable<T>::value>
struct iter_ref;

template <typename T> struct iter_ref<T, false> {};
template <typename T> struct iter_ref<T, true> {
    using type = decltype(*std::declval<T &>());
};

template <typename T>
using iter_ref_t = typename deep::core::detail::span_impl::iter_ref<T>::type;

template <typename From, typename Span>
struct allow_element_conversion : std::is_convertible<From(*)[], typename Span::element_type(*)[]>
{
};

template <typename Span, typename Array, typename UnqualifiedArray>
struct array_constructor_impl;

template <typename Span, typename Array, typename ArrayElementType, std::size_t ArraySize>
struct array_constructor_impl<Span, Array, ArrayElementType[ArraySize]>
{
    static constexpr bool is_enabled = deep::core::detail::span_impl::allow_element_conversion<
                                           ArrayElementType,
                                           Span
                                       >::value && (Span::extent == deep::core::dynamic_extent || Span::extent == ArraySize);
};

template <typename Span, typename Array, typename ArrayElementType, std::size_t ArraySize>
struct array_constructor_impl<Span, Array, std::array<ArrayElementType, ArraySize>>
{
    static constexpr bool is_enabled = deep::core::detail::span_impl::allow_element_conversion<
                                           std::remove_pointer_t<decltype(std::declval<Array>().data())>,
                                           Span
                                       >::value && (Span::extent == deep::core::dynamic_extent || Span::extent == ArraySize);

};

template <typename Span, typename Array>
struct array_constructor : deep::core::detail::span_impl::array_constructor_impl<Span, Array, deep::core::remove_cvref_t<Array>>
{
};

template <typename ThisSpan, typename OtherElementType, std::size_t OtherExtent>
struct conversion_copy_constructor
{
    static constexpr bool is_enabled = deep::core::detail::span_impl::allow_element_conversion<
                                           OtherElementType,
                                           ThisSpan
                                       >::value && (ThisSpan::extent == deep::core::dynamic_extent ||
                                                    OtherExtent == deep::core::dynamic_extent ||
                                                    OtherExtent == ThisSpan::extent);

    static constexpr bool is_explicit = ThisSpan::extent != deep::core::dynamic_extent &&
                                        OtherExtent == deep::core::dynamic_extent;
};

template <typename Span, typename It, typename = void>
struct is_supported_iterator_impl : std::false_type {};

template <typename Span, typename It>
struct is_supported_iterator_impl<Span, It, deep::core::void_t<deep::core::detail::span_impl::iter_ref_t<It>>>
    : deep::core::conjunction<
          deep::core::detail::span_impl::allow_element_conversion<std::remove_reference_t<deep::core::detail::span_impl::iter_ref_t<It>>, Span>,
          std::is_pointer<It> /* No C++20 isso daqui é o 'concept' std::contiguous_iterator que é impossível (ou quase impossível) de implementar no C++14 */
      >
{
};

template <typename Span, typename It>
struct is_supported_iterator : deep::core::detail::span_impl::is_supported_iterator_impl<Span, It>
{
};

template <typename Span, typename It, typename End>
struct is_supported_iterator_pair : std::false_type {};

} /* span_impl */
} /* detail */

template <typename ElementType, std::size_t Extent = deep::core::dynamic_extent>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE span
{
public:
    using element_type     = ElementType;
    using value_type       = deep::core::remove_cvref_t<ElementType>;
    using size_type        = std::size_t;
    using difference_type  = std::ptrdiff_t;
    using pointer          = span::element_type *;
    using const_pointer    = const span::element_type *;
    using reference        = span::element_type &;
    using const_reference  = const span::element_type &;
    using iterator         = span::pointer;
    using reverse_iterator = std::reverse_iterator<span::iterator>;
    static constexpr span::size_type extent = Extent;

    template <std::size_t E = span::extent, std::enable_if_t<E == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr span() noexcept
        : data_{nullptr}
    {
    }

    template <
        typename It,
        std::enable_if_t<
            deep::core::detail::span_impl::is_supported_iterator<span, It>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit span(It first, span::size_type /*count*/)
        : data_{deep::core::to_address(first)}
    {
    }

    template <
        std::size_t N,
        std::enable_if_t<
            deep::core::detail::span_impl::array_constructor<span, span::element_type (&)[N]>::is_enabled,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr span(span::element_type (&arr)[N]) noexcept
        : data_{arr}
    {
    }

    template <
        typename T,
        std::size_t N,
        std::enable_if_t<
            deep::core::detail::span_impl::array_constructor<span, std::array<T, N> &>::is_enabled,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr span(std::array<T, N> &arr) noexcept
        : data_{arr.data()}
    {
    }

    template <
        typename T,
        std::size_t N,
        std::enable_if_t<
            deep::core::detail::span_impl::array_constructor<span, const std::array<T, N> &>::is_enabled,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr span(const std::array<T, N> &arr) noexcept
        : data_{arr.data()}
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span(const span &) noexcept = default;

    template <
        typename OtherElementType,
        std::size_t OtherExtent,
        std::enable_if_t<
            deep::core::detail::span_impl::conversion_copy_constructor<span, OtherElementType, OtherExtent>::is_enabled &&
            deep::core::detail::span_impl::conversion_copy_constructor<span, OtherElementType, OtherExtent>::is_explicit,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit span(const deep::core::span<OtherElementType, OtherExtent> &other) noexcept
        : data_{other.data()}
    {
    }

    template <
        typename OtherElementType,
        std::size_t OtherExtent,
        std::enable_if_t<
            deep::core::detail::span_impl::conversion_copy_constructor<span, OtherElementType, OtherExtent>::is_enabled &&
            !deep::core::detail::span_impl::conversion_copy_constructor<span, OtherElementType, OtherExtent>::is_explicit,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span(const deep::core::span<OtherElementType, OtherExtent> &other) noexcept
        : data_{other.data()}
    {
    }

//    template <std::size_t Count>
//    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr deep::core::span<span::element_type, Count> first() const
//    {
//        static_assert(Count <= span::extent, "Invalid value for the 'Count' parameter");
//        return {this->data_, Count};
//    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span::pointer data() const noexcept {
        return this->data_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span::size_type size() const noexcept {
        return span::extent;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span &operator=(const span &) noexcept = default;

    /*
    * TODO: implementar
    *
    * template <typename It, typename End>
    * constexpr explicit span(It first, End last);
    *
    * template <typename R>
    * constexpr explicit span(R &&r);
    */

private:
    span::pointer data_;
};

template <typename ElementType>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE span<ElementType, deep::core::dynamic_extent>
{
public:
    using element_type     = ElementType;
    using value_type       = deep::core::remove_cvref_t<ElementType>;
    using size_type        = std::size_t;
    using difference_type  = std::ptrdiff_t;
    using pointer          = span::element_type *;
    using const_pointer    = const span::element_type *;
    using reference        = span::element_type &;
    using const_reference  = const span::element_type &;
    using iterator         = span::pointer;
    using reverse_iterator = std::reverse_iterator<span::iterator>;
    static constexpr span::size_type extent = deep::core::dynamic_extent;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span() noexcept
        : data_{nullptr}, size_{0}
    {
    }

    template <
        typename It,
        std::enable_if_t<
            deep::core::detail::span_impl::is_supported_iterator<span, It>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr span(It first, span::size_type count)
        : data_{deep::core::to_address(first)},
          size_{count}
    {
    }

    template <std::size_t N>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr span(span::element_type (&arr)[N]) noexcept
        : data_{arr},
          size_{N}
    {
        static_assert(deep::core::detail::span_impl::array_constructor<span, decltype(arr)>::is_enabled,
                      "This should never happen D:");
    }

    template <
        typename T,
        std::size_t N,
        std::enable_if_t<
            deep::core::detail::span_impl::array_constructor<span, std::array<T, N> &>::is_enabled,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr span(std::array<T, N> &arr) noexcept
        : data_{arr.data()},
          size_{N}
    {
    }

    template <
        typename T,
        std::size_t N,
        std::enable_if_t<
            deep::core::detail::span_impl::array_constructor<span, const std::array<T, N> &>::is_enabled,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr span(const std::array<T, N> &arr) noexcept
        : data_{arr.data()}
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span(const span &) noexcept = default;

    template <
        typename OtherElementType,
        std::size_t OtherExtent,
        std::enable_if_t<
            deep::core::detail::span_impl::conversion_copy_constructor<span, OtherElementType, OtherExtent>::is_enabled,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr span(const deep::core::span<OtherElementType, OtherExtent> &other) noexcept
        : data_{other.data()},
          size_{other.size()}
    {
        static_assert(!deep::core::detail::span_impl::conversion_copy_constructor<span, OtherElementType, OtherExtent>::is_explicit,
                      "This should never happen D:");
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span::pointer data() const noexcept {
        return this->data_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span::size_type size() const noexcept {
        return this->size_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr span &operator=(const span &) noexcept = default;

    /*
    * TODO: implementar
    *
    * template <typename It>
    * constexpr span(It first, span::size_type count);
    *
    * template <typename It, typename End>
    * constexpr span(It first, End last);
    *
    * template <typename R>
    * constexpr span(R &&r);
    */

private:
    span::pointer data_;
    span::size_type size_;
};

/* TODO: deduction guides */

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_SPAN_HPP_INCLUDED */
