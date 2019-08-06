#ifndef DEEP_CORE_DETAIL_VISITABLEUNION_HPP_INCLUDED
#define DEEP_CORE_DETAIL_VISITABLEUNION_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/utility.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

template <typename... T> class visitable_union;

namespace visitable_union_impl {

struct valueless_t {};

template <std::size_t AlternativeCount, typename... PossibleIndexTypes>
struct index_impl;

template <std::size_t AlternativeCount> struct index_impl<AlternativeCount> {
    using type = std::size_t;
};

template <std::size_t AlternativeCount, typename T, typename... RemainingTypes>
struct index_impl<AlternativeCount, T, RemainingTypes...> {
    using type = std::conditional_t<
                     (AlternativeCount < std::numeric_limits<T>::max()),
                     T,
                     typename deep::core::detail::visitable_union_impl::index_impl<
                         AlternativeCount,
                         RemainingTypes...
                     >::type
                 >;
};

template <typename... T>
struct index : deep::core::detail::visitable_union_impl::index_impl<
                           sizeof...(T),
                           unsigned char,
                           unsigned short int,
                           unsigned int,
                           unsigned long int,
                           unsigned long long int
                       >
{
    static constexpr auto npos_value = typename index::type(-1);
};

template <typename T, std::size_t Index>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE alternative
{
    using value_type = T;

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit alternative(deep::core::in_place_t, Args&&... a)
        : value_(std::forward<Args>(a)...)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static constexpr std::size_t get_index() noexcept {
        return Index;
    }

    value_type value_;
};

template <bool IsDestructible, bool IsTriviallyDestructible, std::size_t N, typename... T>
union storage;

template <bool IsDestructible, bool IsTriviallyDestructible, std::size_t N>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<IsDestructible, IsTriviallyDestructible, N>
{
    template <std::size_t>
    using alternative_type_at = void;
};

template <bool IsTriviallyDestructible, std::size_t N, typename T, typename... Remaining>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<false, IsTriviallyDestructible, N, T, Remaining...>
{
    using alternative_type = deep::core::detail::visitable_union_impl::alternative<T, N>;
    using sub_storage_type = deep::core::detail::visitable_union_impl::storage<false, IsTriviallyDestructible, N + 1, Remaining...>;

    /*
    * Este alias está sendo utilizado no lugar do 'auto' no tipo de retorno por causa
    * de um bug do GCC que foi corrigido na versão 6.1.0.
    *
    * Detalhes aqui: https://gcc.gnu.org/bugzilla/show_bug.cgi?id=60943
    */
    template <std::size_t I>
    using alternative_type_at = std::conditional_t<
                                    I == 0,
                                    alternative_type,
                                    typename sub_storage_type::template alternative_type_at<I - 1>
                                >;

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit storage(deep::core::detail::visitable_union_impl::valueless_t) noexcept
        : dummy_()
    {
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::in_place_index_t<0>, Args &&... a)
        : head_(deep::core::in_place_t(), std::forward<Args>(a)...)
    {
    }

    template <std::size_t I, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::in_place_index_t<I>, Args &&... a)
        : tail_(deep::core::in_place_index_t<I - 1>(), std::forward<Args>(a)...)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(const storage &) = default;
    ~storage() = delete;

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type &get_alternative() & noexcept {
        return this->head_;
    }

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type &get_alternative() const & noexcept {
        return this->head_;
    }

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type &&get_alternative() && noexcept {
        return std::move(this->head_);
    }

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type &&get_alternative() const && noexcept {
        return std::move(this->head_);
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type_at<I> &get_alternative() & noexcept {
        return this->tail_.template get_alternative<I - 1>();
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type_at<I> &get_alternative() const & noexcept {
        return this->tail_.template get_alternative<I - 1>();
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type_at<I> &&get_alternative() && noexcept {
        return std::move(this->tail_).template get_alternative<I - 1>();
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type_at<I> &&get_alternative() const && noexcept {
        return std::move(this->tail_).template get_alternative<I - 1>();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(const storage &) = default;

private:
    char dummy_;
    storage::alternative_type head_;
    storage::sub_storage_type tail_;
};

template <std::size_t N, typename T, typename... Remaining>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<true, false, N, T, Remaining...>
{
    using alternative_type = deep::core::detail::visitable_union_impl::alternative<T, N>;
    using sub_storage_type = deep::core::detail::visitable_union_impl::storage<true, false, N + 1, Remaining...>;

    /*
    * Este alias está sendo utilizado no lugar do 'auto' no tipo de retorno por causa
    * de um bug do GCC que foi corrigido na versão 6.1.0.
    *
    * Detalhes aqui: https://gcc.gnu.org/bugzilla/show_bug.cgi?id=60943
    */
    template <std::size_t I>
    using alternative_type_at = std::conditional_t<
                                    I == 0,
                                    alternative_type,
                                    typename sub_storage_type::template alternative_type_at<I - 1>
                                >;

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit storage(deep::core::detail::visitable_union_impl::valueless_t) noexcept
        : dummy_()
    {
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::in_place_index_t<0>, Args &&... a)
        : head_(deep::core::in_place_t(), std::forward<Args>(a)...)
    {
    }

    template <std::size_t I, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::in_place_index_t<I>, Args &&... a)
        : tail_(deep::core::in_place_index_t<I - 1>(), std::forward<Args>(a)...)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(const storage &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~storage() {}

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type &get_alternative() & noexcept {
        return this->head_;
    }

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type &get_alternative() const & noexcept {
        return this->head_;
    }

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type &&get_alternative() && noexcept {
        return std::move(this->head_);
    }

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type &&get_alternative() const && noexcept {
        return std::move(this->head_);
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type_at<I> &get_alternative() & noexcept {
        return this->tail_.template get_alternative<I - 1>();
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type_at<I> &get_alternative() const & noexcept {
        return this->tail_.template get_alternative<I - 1>();
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type_at<I> &&get_alternative() && noexcept {
        return std::move(this->tail_).template get_alternative<I - 1>();
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type_at<I> &&get_alternative() const && noexcept {
        return std::move(this->tail_).template get_alternative<I - 1>();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(const storage &) = default;

private:
    char dummy_;
    storage::alternative_type head_;
    storage::sub_storage_type tail_;
};

template <std::size_t N, typename T, typename... Remaining>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<true, true, N, T, Remaining...>
{
    using alternative_type = deep::core::detail::visitable_union_impl::alternative<T, N>;
    using sub_storage_type = deep::core::detail::visitable_union_impl::storage<true, true, N + 1, Remaining...>;

    /*
    * Este alias está sendo utilizado no lugar do 'auto' no tipo de retorno por causa
    * de um bug do GCC que foi corrigido na versão 6.1.0.
    *
    * Detalhes aqui: https://gcc.gnu.org/bugzilla/show_bug.cgi?id=60943
    */
    template <std::size_t I>
    using alternative_type_at = std::conditional_t<
                                    I == 0,
                                    alternative_type,
                                    typename sub_storage_type::template alternative_type_at<I - 1>
                                >;

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit storage(deep::core::detail::visitable_union_impl::valueless_t) noexcept
        : dummy_()
    {
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::in_place_index_t<0>, Args &&... a)
        : head_(deep::core::in_place_t(), std::forward<Args>(a)...)
    {
    }

    template <std::size_t I, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit storage(deep::core::in_place_index_t<I>, Args &&... a)
        : tail_(deep::core::in_place_index_t<I - 1>(), std::forward<Args>(a)...)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage(const storage &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~storage() = default;

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type &get_alternative() & noexcept {
        return this->head_;
    }

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type &get_alternative() const & noexcept {
        return this->head_;
    }

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type &&get_alternative() && noexcept {
        return std::move(this->head_);
    }

    template <std::size_t I, std::enable_if_t<I == 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type &&get_alternative() const && noexcept {
        return std::move(this->head_);
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type_at<I> &get_alternative() & noexcept {
        return this->tail_.template get_alternative<I - 1>();
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type_at<I> &get_alternative() const & noexcept {
        return this->tail_.template get_alternative<I - 1>();
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr storage::alternative_type_at<I> &&get_alternative() && noexcept {
        return std::move(this->tail_).template get_alternative<I - 1>();
    }

    template <std::size_t I, std::enable_if_t<I != 0, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const storage::alternative_type_at<I> &&get_alternative() const && noexcept {
        return std::move(this->tail_).template get_alternative<I - 1>();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(const storage &) = default;

private:
    char dummy_;
    storage::alternative_type head_;
    storage::sub_storage_type tail_;
};

template <typename... T>
using storage_t = deep::core::detail::visitable_union_impl::storage<
                      deep::core::conjunction<std::is_destructible<T>...>::value,
                      deep::core::conjunction<std::is_trivially_destructible<T>...>::value,
                      0,
                      T...
                  >;

struct DEEPBASE_CORE_VISIBILITY_HIDDEN union_visitor
{
private:
    template <typename F, typename... Funcs>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr void check_visitor_return_type() noexcept {
        static_assert(deep::core::conjunction<std::is_same<F, Funcs>...>::value, "The visitor must have a single return type");
    }

    template <std::size_t... AlternativeIndexes>
    struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE dispatcher
    {
        template <typename Func, typename... Unions>
        DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) do_dispatch(Func &&f, Unions &&... u) {
            return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), std::forward<Unions>(u).template get_alternative<AlternativeIndexes>()...);
        }
    };

    template <typename Func, typename... Unions, std::size_t... AlternativeIndexes>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_dispatcher(std::index_sequence<AlternativeIndexes...>) {
        return union_visitor::dispatcher<AlternativeIndexes...>::template do_dispatch<Func, Unions...>;
    }

    template <typename... Funcs>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_array(Funcs &&... f) {
        union_visitor::check_visitor_return_type<deep::core::remove_cvref_t<Funcs>...>();

        using array_type = std::array<std::common_type_t<deep::core::remove_cvref_t<Funcs>...>, sizeof...(Funcs)>;

        return array_type{{std::forward<Funcs>(f)...}};
    }

    template <typename Func, typename... Unions, std::size_t... AlternativeIndexes>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_matrix_impl(std::index_sequence<AlternativeIndexes...> is) {
        return union_visitor::make_dispatcher<Func, Unions...>(is);
    }

#if defined(DEEP_COMPILER_MSVC)
    template <typename, std::size_t> struct workaround_msvc_expansion_pack_bug;

    template <std::size_t N, std::size_t... I>
    struct workaround_msvc_expansion_pack_bug<std::index_sequence<I...>, N> : std::index_sequence<I..., N>
    {
    };

    template <typename Func, typename... Unions, std::size_t... CurrentRankIndexes, std::size_t... NewRankIndexes, typename... RemainingRanks>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_matrix_impl(std::index_sequence<CurrentRankIndexes...>, std::index_sequence<NewRankIndexes...>, RemainingRanks... rr) {
        using current_rank_index_sequence = std::index_sequence<CurrentRankIndexes...>;

        return union_visitor::make_functor_array(
            union_visitor::make_functor_matrix_impl<Func, Unions...>(
                workaround_msvc_expansion_pack_bug<current_rank_index_sequence, NewRankIndexes>{},
                rr...
            )...
        );
    }
#else
    template <typename Func, typename... Unions, std::size_t... CurrentRankIndexes, std::size_t... NewRankIndexes, typename... RemainingRanks>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_matrix_impl(std::index_sequence<CurrentRankIndexes...>, std::index_sequence<NewRankIndexes...>, RemainingRanks... rr) {
        return union_visitor::make_functor_array(
            union_visitor::make_functor_matrix_impl<Func, Unions...>(
                std::index_sequence<CurrentRankIndexes..., NewRankIndexes>{},
                rr...
            )...
        );
    }
#endif

    template <typename Func, typename... Unions>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_matrix() {
        return union_visitor::make_functor_matrix_impl<Func, Unions...>(
            std::index_sequence<>{},
            std::make_index_sequence<deep::core::remove_cvref_t<Unions>::alternative_count()>{}...
        );
    }

    template<std::size_t I, typename Func, typename... Unions>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_diagonal_impl() {
        /* O deep::core::type_identity na linha abaixo é só para poder gerar uma sequencia de I */
        return union_visitor::make_dispatcher<Func, Unions...>(std::index_sequence<(deep::core::type_identity<Unions>{}, I)...>{});
    }

    template <typename Func, typename... Unions, std::size_t... AlternativeIndexes>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_diagonal_impl(std::index_sequence<AlternativeIndexes...>) {
        return union_visitor::make_functor_array(union_visitor::make_functor_diagonal_impl<AlternativeIndexes, Func, Unions...>()...);
    }

    template <typename Func, typename Union, typename... RemainingUnions>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_diagonal() {
        constexpr std::size_t alternative_count = deep::core::remove_cvref_t<Union>::alternative_count();
        static_assert(deep::core::conjunction<std::integral_constant<bool, alternative_count == deep::core::remove_cvref_t<RemainingUnions>::alternative_count()>...>::value, "");
        return union_visitor::make_functor_diagonal_impl<Func, Union, RemainingUnions...>(std::make_index_sequence<alternative_count>{});
    }

    template <typename Func>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr const Func &select_functor_from_matrix(const Func &f) {
        return f;
    }

    template <typename T, std::size_t S, typename... RemainingIndexes>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) select_functor_from_matrix(const std::array<T, S> &elements, std::size_t index, RemainingIndexes... ri) {
        return union_visitor::select_functor_from_matrix(elements[index], ri...);
    }

public:
    template <typename Func, typename... Unions>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) visit_alternative(Func &&f, Unions &&... u) {
        constexpr auto functor_matrix = union_visitor::make_functor_matrix<Func &&, decltype(std::forward<Unions>(u))...>();
        return union_visitor::select_functor_from_matrix(functor_matrix, u.get_index()...)(std::forward<Func>(f), std::forward<Unions>(u)...);
    }

    template <typename Func, typename... Unions>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) visit_alternative_at(std::size_t index, Func &&f, Unions &&... u) {
        constexpr auto functor_diagonal = union_visitor::make_functor_diagonal<Func &&, decltype(std::forward<Unions>(u))...>();
        return functor_diagonal[index](std::forward<Func>(f), std::forward<Unions>(u)...);
    }
};

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline deep::core::detail::visitable_union<T...> &forward_as_union(deep::core::detail::visitable_union<T...> &u)
{
    return u;
}

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline const deep::core::detail::visitable_union<T...> &forward_as_union(const deep::core::detail::visitable_union<T...> &u)
{
    return u;
}

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline deep::core::detail::visitable_union<T...> &&forward_as_union(deep::core::detail::visitable_union<T...> &&u)
{
    return std::move(u);
}

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr inline const deep::core::detail::visitable_union<T...> &&forward_as_union(const deep::core::detail::visitable_union<T...> &&u)
{
    return std::move(u);
}

} /* visitable_union_impl */

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE visitable_union
{
    using storage_type = deep::core::detail::visitable_union_impl::storage_t<T...>;

public:
    using index_info = deep::core::detail::visitable_union_impl::index<T...>;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS explicit constexpr visitable_union(deep::core::detail::visitable_union_impl::valueless_t v) noexcept
        : storage_(v),
          index_(index_info::npos_value)
    {
    }

    template <std::size_t N, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr visitable_union(deep::core::in_place_index_t<N> ip, Args &&... a)
        : storage_(ip, std::forward<Args>(a)...),
          index_(N)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr typename index_info::type get_index() const noexcept {
        return this->index_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool is_valueless() const noexcept {
        return this->index_ == index_info::npos_value;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr static std::size_t alternative_count() noexcept {
        return sizeof...(T);
    }

    template <std::size_t N>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr typename storage_type::template alternative_type_at<N> &get_alternative() & noexcept {
        return this->storage_.template get_alternative<N>();
    }

    template <std::size_t N>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const typename storage_type::template alternative_type_at<N> &get_alternative() const & noexcept {
        return this->storage_.template get_alternative<N>();
    }

    template <std::size_t N>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr typename storage_type::template alternative_type_at<N> &&get_alternative() && noexcept {
        return std::move(this->storage_).template get_alternative<N>();
    }

    template <std::size_t N>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr const typename storage_type::template alternative_type_at<N> &&get_alternative() const && noexcept {
        return std::move(this->storage_).template get_alternative<N>();
    }

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void set_index(typename index_info::type i) noexcept {
        this->index_ = i;
    }

private:
    visitable_union::storage_type storage_;
    typename index_info::type index_;
};

template <typename Func, typename... Unions>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr decltype(auto) visit_union_alternative(Func &&f, Unions &&... u)
{
    return deep::core::detail::visitable_union_impl::union_visitor::visit_alternative(
               std::forward<Func>(f),
               deep::core::detail::visitable_union_impl::forward_as_union(std::forward<Unions>(u))...
           );
}

template <typename Func, typename... Unions>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr decltype(auto) visit_union_alternative_at(std::size_t index, Func &&f, Unions &&... u)
{
    return deep::core::detail::visitable_union_impl::union_visitor::visit_alternative_at(
               index,
               std::forward<Func>(f),
               deep::core::detail::visitable_union_impl::forward_as_union(std::forward<Unions>(u))...
           );
}

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_VISITABLEUNION_HPP_INCLUDED */
