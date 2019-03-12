#ifndef DEEP_CORE_VARIANT_HPP_INCLUDED
#define DEEP_CORE_VARIANT_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/show_message_and_exit.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/utility.hpp"

#include <algorithm>
#include <functional>
#include <array>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename... T> class variant;

DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr static inline std::size_t variant_npos() noexcept {
    return std::size_t(-1);
}

namespace detail {
namespace variant_impl {

/*
* Este tipo é utilizado para transformar um tipo em 'dependent type' para que seja possível, por exemplo,
* habilitar o construtor padrão somente em alguns casos.
*/
template <typename T, typename>
struct delay_evaluation : T {};

template <typename T>
struct identity { using type = T; };

template <typename T> struct is_in_place_type_impl : std::false_type {};
template <typename T> struct is_in_place_type_impl<deep::core::in_place_type_t<T>> : std::true_type {};

template <typename T>
struct is_in_place_type : deep::core::detail::variant_impl::is_in_place_type_impl<deep::core::remove_cvref_t<T>> {};

template <typename T> struct is_in_place_index_impl : std::false_type {};
template <std::size_t I> struct is_in_place_index_impl<deep::core::in_place_index_t<I>> : std::true_type {};

template <typename T>
struct is_in_place_index : deep::core::detail::variant_impl::is_in_place_index_impl<deep::core::remove_cvref_t<T>> {};

struct valueless_t {};

template <std::size_t AlternativeCount, typename... PossibleIndexTypes>
struct variant_index_impl;

template <std::size_t AlternativeCount> struct variant_index_impl<AlternativeCount> {
    using type = std::size_t;
};

template <std::size_t AlternativeCount, typename T, typename... RemainingTypes>
struct variant_index_impl<AlternativeCount, T, RemainingTypes...> {
    using type = std::conditional_t<
                     (AlternativeCount < std::numeric_limits<T>::max()),
                     T,
                     typename deep::core::detail::variant_impl::variant_index_impl<
                         AlternativeCount,
                         RemainingTypes...
                     >::type
                 >;
};

template <typename... T>
struct variant_index : deep::core::detail::variant_impl::variant_index_impl<
                           sizeof...(T),
                           unsigned char,
                           unsigned short int,
                           unsigned int,
                           unsigned long int,
                           unsigned long long int
                       >
{
    static constexpr auto npos_value = typename variant_index::type(-1);
};

template <typename... T> struct best_conversion_match_impl;

template <> struct best_conversion_match_impl<> {};
template <typename T> struct best_conversion_match_impl<T> {
    deep::core::detail::variant_impl::identity<T> operator()(T) const noexcept;
};

template <typename T, typename... Remaining> struct best_conversion_match_impl<T, Remaining...> : deep::core::detail::variant_impl::best_conversion_match_impl<Remaining...> {
    using deep::core::detail::variant_impl::best_conversion_match_impl<Remaining...>::operator();

    deep::core::detail::variant_impl::identity<T> operator()(T) const noexcept;
};

template <typename T, typename U> struct best_conversion_match {};

template <typename T, typename... Alternatives>
struct best_conversion_match<T, deep::core::variant<Alternatives...>>
    : deep::core::invoke_result<deep::core::detail::variant_impl::best_conversion_match_impl<Alternatives...>, T &&>
{
};

template <typename T, typename U>
using best_conversion_match_t = typename deep::core::detail::variant_impl::best_conversion_match<T, U>::type::type;

template <typename... Alternatives>
struct find_unambiguous_index_impl {
    template <typename T>
    constexpr static bool appears_only_once() noexcept {
        constexpr bool array_same[] = {std::is_same<T, Alternatives>::value...};
        bool same_found = false;

        for(std::size_t n = 0; n < sizeof...(Alternatives); ++n) {
            if(array_same[n]) {
                if(same_found)
                    return false;

                same_found = true;
            }
        }

        return same_found;
    }

    template <typename T>
    constexpr static std::size_t first_index_found() noexcept {
        constexpr bool array_same[] = {std::is_same<T, Alternatives>::value...};

        for(std::size_t n = 0; n < sizeof...(Alternatives); ++n) {
            if(array_same[n])
                return n;
        }

        return deep::core::variant_npos();
    }
};

template <bool TypeAppearsOnceInAlternatives, std::size_t TypeIndex> struct find_unambiguous_index_base;

template <std::size_t I>
struct find_unambiguous_index_base<false, I> {};

template <>
struct find_unambiguous_index_base<true, deep::core::variant_npos()> {};

template <std::size_t I>
struct find_unambiguous_index_base<true, I> : std::integral_constant<std::size_t, I> {};

template <typename T, typename U> struct find_unambiguous_index {};

template <typename T, typename... Alternatives>
struct find_unambiguous_index<T, deep::core::variant<Alternatives...>>
    : deep::core::detail::variant_impl::find_unambiguous_index_base<
          deep::core::detail::variant_impl::find_unambiguous_index_impl<Alternatives...>::template appears_only_once<T>(),
          deep::core::detail::variant_impl::find_unambiguous_index_impl<Alternatives...>::template first_index_found<T>()
      >
{
};

template <std::size_t I, std::size_t N, typename T, typename... RemainingTypes> struct alternative_impl {
    using type = typename deep::core::detail::variant_impl::alternative_impl<I, N + 1, RemainingTypes...>::type;
};

template <std::size_t I, typename T, typename... RemainingTypes> struct alternative_impl<I, I, T, RemainingTypes...> {
    using type = T;
};

template <std::size_t N, typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE alternative
{
    using value_type = T;

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit alternative(deep::core::in_place_t, Args&&... a)
        : value_(std::forward<Args>(a)...)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static constexpr std::size_t get_index() noexcept {
        return N;
    }

    value_type value_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN storage_acessor
{
    template <typename VariantStorage>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto &&get_alternative(deep::core::in_place_index_t<0>, VariantStorage &&storage) noexcept {
        return std::forward<VariantStorage>(storage).head_;
    }

    template <std::size_t I, typename VariantStorage>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto &&get_alternative(deep::core::in_place_index_t<I>, VariantStorage &&storage) noexcept {
        return storage_acessor::get_alternative(deep::core::in_place_index_t<I - 1>(), std::forward<VariantStorage>(storage).tail_);
    }
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN base_acessor
{
    template <std::size_t I, typename VariantBase>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto &&get_alternative(VariantBase &&v) noexcept {
        return deep::core::detail::variant_impl::storage_acessor::get_alternative(deep::core::in_place_index_t<I>(), std::forward<VariantBase>(v).storage_);
    }
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN variant_acessor
{
    template <std::size_t I, typename Variant>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto &&get_alternative(Variant &&var) noexcept {
        return deep::core::detail::variant_impl::base_acessor::get_alternative<I>(std::forward<Variant>(var).as_base());
    }

    template <std::size_t I, typename Variant>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto &&get_value(Variant &&var) noexcept {
        return variant_acessor::get_alternative<I>(std::forward<Variant>(var)).value_;
    }
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN variant_base_visitor
{
private:
    template <typename F, typename... Funcs>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr void check_visitor_return_type() noexcept {
        static_assert(deep::core::conjunction<std::is_same<F, Funcs>...>::value, "The visitor must have a single return type");
    }

    template <std::size_t... VariantIndexes>
    struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE dispatcher
    {
        template <typename Func, typename... VariantBases>
        DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) do_dispatch(Func &&f, VariantBases &&... vars) {
            return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Func>(f), deep::core::detail::variant_impl::base_acessor::get_alternative<VariantIndexes>(std::forward<VariantBases>(vars))...);
        }
    };

    template <typename Func, typename... VariantBases, std::size_t... VariantIndexes>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_dispatcher(std::index_sequence<VariantIndexes...>) {
        return variant_base_visitor::dispatcher<VariantIndexes...>::template do_dispatch<Func, VariantBases...>;
    }

    template <typename... Funcs>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_array(Funcs &&... f) {
        variant_base_visitor::check_visitor_return_type<deep::core::remove_cvref_t<Funcs>...>();

        using array_type = std::array<std::common_type_t<deep::core::remove_cvref_t<Funcs>...>, sizeof...(Funcs)>;

        return array_type{{std::forward<Funcs>(f)...}};
    }

    template <typename Func, typename... VariantBases, std::size_t... VariantIndexes>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_matrix_impl(std::index_sequence<VariantIndexes...> is) {
        return variant_base_visitor::make_dispatcher<Func, VariantBases...>(is);
    }

#if defined(DEEP_COMPILER_MSVC)
    template <typename, std::size_t> struct workaround_msvc_expansion_pack_bug;

    template <std::size_t N, std::size_t... I>
    struct workaround_msvc_expansion_pack_bug<std::index_sequence<I...>, N> : std::index_sequence<I..., N>
    {
    };

    template <typename Func, typename... VariantBases, std::size_t... CurrentRankIndexes, std::size_t... NewRankIndexes, typename... RemainingRanks>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_matrix_impl(std::index_sequence<CurrentRankIndexes...>, std::index_sequence<NewRankIndexes...>, RemainingRanks... rr) {
        using current_rank_index_sequence = std::index_sequence<CurrentRankIndexes...>;

        return variant_base_visitor::make_functor_array(
            variant_base_visitor::make_functor_matrix_impl<Func, VariantBases...>(
                workaround_msvc_expansion_pack_bug<current_rank_index_sequence, NewRankIndexes>{},
                rr...
            )...
        );
    }
#else
    template <typename Func, typename... VariantBases, std::size_t... CurrentRankIndexes, std::size_t... NewRankIndexes, typename... RemainingRanks>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_matrix_impl(std::index_sequence<CurrentRankIndexes...>, std::index_sequence<NewRankIndexes...>, RemainingRanks... rr) {
        return variant_base_visitor::make_functor_array(
            variant_base_visitor::make_functor_matrix_impl<Func, VariantBases...>(
                std::index_sequence<CurrentRankIndexes..., NewRankIndexes>{},
                rr...
            )...
        );
    }
#endif

    template <typename Func, typename... VariantBases>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_matrix() {
        return variant_base_visitor::make_functor_matrix_impl<Func, VariantBases...>(
            std::index_sequence<>{},
            std::make_index_sequence<deep::core::remove_cvref_t<VariantBases>::get_size()>{}...
        );
    }

    template<std::size_t I, typename Func, typename... VariantBases>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_diagonal_impl() {
        /* O deep::core::detail::variant_impl::identity na linha abaixo é só para poder gerar uma sequencia de I */
        return variant_base_visitor::make_dispatcher<Func, VariantBases...>(std::index_sequence<(deep::core::detail::variant_impl::identity<VariantBases>{}, I)...>{});
    }

    template <typename Func, typename... VariantBases, std::size_t... VariantIndexes>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_diagonal_impl(std::index_sequence<VariantIndexes...>) {
        return variant_base_visitor::make_functor_array(variant_base_visitor::make_functor_diagonal_impl<VariantIndexes, Func, VariantBases...>()...);
    }

    template <typename Func, typename VariantBase, typename... RemainingVariantBases>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr auto make_functor_diagonal() {
        constexpr std::size_t alternative_count = deep::core::remove_cvref_t<VariantBase>::get_size();
        static_assert(deep::core::conjunction<std::integral_constant<bool, alternative_count == deep::core::remove_cvref_t<RemainingVariantBases>::get_size()>...>::value, "");
        return variant_base_visitor::make_functor_diagonal_impl<Func, VariantBase, RemainingVariantBases...>(std::make_index_sequence<alternative_count>{});
    }

    template <typename Func>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr const Func &select_functor_from_matrix(const Func &f) {
        return f;
    }

    template <typename T, std::size_t S, typename... RemainingIndexes>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) select_functor_from_matrix(const std::array<T, S> &elements, std::size_t index, RemainingIndexes... ri) {
        return variant_base_visitor::select_functor_from_matrix(elements[index], ri...);
    }

public:
    template <typename Func, typename... VariantBases>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) visit_alternative(Func &&f, VariantBases &&... vars) {
        constexpr auto functor_matrix = variant_base_visitor::make_functor_matrix<Func &&, decltype(std::forward<VariantBases>(vars))...>();
        return variant_base_visitor::select_functor_from_matrix(functor_matrix, vars.get_index()...)(std::forward<Func>(f), std::forward<VariantBases>(vars)...);
    }

    template <typename Func, typename... VariantBases>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) visit_alternative_at(std::size_t index, Func &&f, VariantBases &&... vars) {
        constexpr auto functor_diagonal = variant_base_visitor::make_functor_diagonal<Func &&, decltype(std::forward<VariantBases>(vars))...>();
        return functor_diagonal[index](std::forward<Func>(f), std::forward<VariantBases>(vars)...);
    }
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN variant_visitor
{
private:
    template <typename Visitor>
    struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE value_visitor {
        template <typename... Alternative>
        DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr decltype(auto) operator()(Alternative &&... alt) const {
            return deep::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Visitor>(this->visitor_), std::forward<Alternative>(alt).value_...);
        }

        Visitor &&visitor_;
    };

public:
    template <typename Visitor, typename... Variants>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) visit_alternative(Visitor &&vis, Variants &&... vars) {
        return deep::core::detail::variant_impl::variant_base_visitor::visit_alternative(std::forward<Visitor>(vis), std::forward<Variants>(vars).as_base()...);
    }

    template <typename Visitor, typename... Variants>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) visit_alternative_at(std::size_t index, Visitor &&vis, Variants &&... vars) {
        return deep::core::detail::variant_impl::variant_base_visitor::visit_alternative_at(index, std::forward<Visitor>(vis), std::forward<Variants>(vars).as_base()...);
    }

    template <typename Visitor, typename... Variants>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) visit_value(Visitor &&vis, Variants &&... vars) {
        return variant_visitor::visit_alternative(variant_visitor::value_visitor<Visitor>{std::forward<Visitor>(vis)}, std::forward<Variants>(vars)...);
    }

    template <typename Visitor, typename... Variants>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static constexpr decltype(auto) visit_value_at(std::size_t index, Visitor &&vis, Variants &&... vars) {
        return variant_visitor::visit_alternative_at(index, variant_visitor::value_visitor<Visitor>{std::forward<Visitor>(vis)}, std::forward<Variants>(vars)...);
    }
};

template <std::size_t I, typename Variant>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr auto &&get_impl(Variant &&var)
{
    if(var.index() != I)
        deep::core::show_message_and_exit("[deep::core::detail::variant_impl::get_impl]: var.index() != I", 1);

    return deep::core::detail::variant_impl::variant_acessor::get_value<I>(std::forward<Variant>(var));
}

template <std::size_t I, typename Variant>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr auto *get_if_impl(Variant *var) noexcept
{
    return (var == nullptr || var->index() != I) ? nullptr : std::addressof(deep::core::detail::variant_impl::variant_acessor::get_value<I>(*var));
}

template <typename T, typename H = std::hash<T>>
struct meet_hash_requirements : std::integral_constant<
                                    bool,
                                    std::is_default_constructible<H>::value &&
                                    std::is_copy_constructible<H>::value &&
                                    std::is_move_constructible<H>::value &&
                                    std::is_copy_assignable<H>::value &&
                                    std::is_move_assignable<H>::value &&
                                    deep::core::is_invocable_r<std::size_t, H, const T &>::value
                                >
{
};

template <bool IsEnabledForAllTypes, typename... T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE hash_impl;

template <typename... T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE hash_impl<false, T...>
{
    hash_impl() = delete;
    hash_impl(hash_impl &&) = delete;
    hash_impl(const hash_impl &) = delete;
    ~hash_impl() = delete;

    hash_impl &operator=(hash_impl &&) = delete;
    hash_impl &operator=(const hash_impl &) = delete;
};

template <typename... T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE hash_impl<true, T...>
{
    using argument_type = deep::core::variant<T...>;
    using result_type = std::size_t;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS inline result_type operator()(const argument_type &v) const noexcept {
        if(v.valueless_by_exception())
            return 470678920;

        std::size_t alternative_hash_value = deep::core::detail::variant_impl::variant_visitor::visit_alternative([](const auto &alt) {
                                                 return std::hash<typename deep::core::remove_cvref_t<decltype(alt)>::value_type>{}(alt.value_);
                                             }, v);

        return alternative_hash_value ^ v.index();
    }
};

template <typename... T>
using hash_impl_t = deep::core::detail::variant_impl::hash_impl<
                        deep::core::conjunction<
                            deep::core::detail::variant_impl::meet_hash_requirements<std::remove_const_t<T>>...
                        >::value,
                        T...
                    >;

enum class special_member_avaiability : int {
    unavailable,
    available,
    trivially_available
};

DEEPBASE_CORE_VISIBILITY_HIDDEN static constexpr deep::core::detail::variant_impl::special_member_avaiability get_member_availability_impl(bool is_available, bool is_trivially_available)
{
    if(is_trivially_available)
        return deep::core::detail::variant_impl::special_member_avaiability::trivially_available;

    if(is_available)
        return deep::core::detail::variant_impl::special_member_avaiability::available;

    return deep::core::detail::variant_impl::special_member_avaiability::unavailable;
}

template <template <typename> class Trait, template <typename> class TrivialTrait, typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE static constexpr deep::core::detail::variant_impl::special_member_avaiability get_special_member_availability() noexcept {
    constexpr const deep::core::detail::variant_impl::special_member_avaiability values[] = {
        deep::core::detail::variant_impl::get_member_availability_impl(Trait<T>::value, TrivialTrait<T>::value)...
    };

    deep::core::detail::variant_impl::special_member_avaiability result = deep::core::detail::variant_impl::special_member_avaiability::trivially_available;

    for(auto v : values) {
        if(static_cast<int>(v) < static_cast<int>(result))
            result = v;
    }

    return result;
}

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr static deep::core::detail::variant_impl::special_member_avaiability get_default_constructor_availability() noexcept {
    return deep::core::detail::variant_impl::get_special_member_availability<std::is_default_constructible, std::is_trivially_default_constructible, T...>();
}

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr static deep::core::detail::variant_impl::special_member_avaiability get_move_constructor_availability() noexcept {
    return deep::core::detail::variant_impl::get_special_member_availability<std::is_move_constructible, std::is_trivially_move_constructible, T...>();
}

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr static deep::core::detail::variant_impl::special_member_avaiability get_copy_constructor_availability() noexcept {
    return deep::core::detail::variant_impl::get_special_member_availability<std::is_copy_constructible, std::is_trivially_copy_constructible, T...>();
}

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr static deep::core::detail::variant_impl::special_member_avaiability get_destructor_availability() noexcept {
    return deep::core::detail::variant_impl::get_special_member_availability<std::is_destructible, std::is_trivially_destructible, T...>();
}

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr static deep::core::detail::variant_impl::special_member_avaiability get_move_assignment_availability() noexcept {
    return deep::core::detail::variant_impl::get_special_member_availability<std::is_move_assignable, std::is_trivially_move_assignable, T...>();
}

template <typename... T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr static deep::core::detail::variant_impl::special_member_avaiability get_copy_assignment_availability() noexcept {
    return deep::core::detail::variant_impl::get_special_member_availability<std::is_copy_assignable, std::is_trivially_copy_assignable, T...>();
}

template <deep::core::detail::variant_impl::special_member_avaiability DestructorAvailability, std::size_t N, typename... T>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage;

template <deep::core::detail::variant_impl::special_member_avaiability DestructorAvailability, std::size_t N>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<DestructorAvailability, N>
{
};

template <std::size_t N, typename T, typename... Remaining>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<deep::core::detail::variant_impl::special_member_avaiability::unavailable, N, T, Remaining...>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit storage(deep::core::detail::variant_impl::valueless_t) noexcept : dummy_()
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

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(const storage &) = default;

private:
    friend deep::core::detail::variant_impl::storage_acessor;

    char dummy_;
    deep::core::detail::variant_impl::alternative<N, T> head_;
    deep::core::detail::variant_impl::storage<deep::core::detail::variant_impl::special_member_avaiability::unavailable, N + 1, Remaining...> tail_;
};

template <std::size_t N, typename T, typename... Remaining>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<deep::core::detail::variant_impl::special_member_avaiability::available, N, T, Remaining...>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit storage(deep::core::detail::variant_impl::valueless_t) noexcept : dummy_()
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

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(const storage &) = default;

private:
    friend deep::core::detail::variant_impl::storage_acessor;

    char dummy_;
    deep::core::detail::variant_impl::alternative<N, T> head_;
    deep::core::detail::variant_impl::storage<deep::core::detail::variant_impl::special_member_avaiability::available, N + 1, Remaining...> tail_;
};

template <std::size_t N, typename T, typename... Remaining>
union DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage<deep::core::detail::variant_impl::special_member_avaiability::trivially_available, N, T, Remaining...>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr explicit storage(deep::core::detail::variant_impl::valueless_t) noexcept : dummy_()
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

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(storage &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS storage &operator=(const storage &) = default;

private:
    friend deep::core::detail::variant_impl::storage_acessor;

    char dummy_;
    deep::core::detail::variant_impl::alternative<N, T> head_;
    deep::core::detail::variant_impl::storage<deep::core::detail::variant_impl::special_member_avaiability::trivially_available, N + 1, Remaining...> tail_;
};

template <std::size_t N, typename... T>
using storage_t = deep::core::detail::variant_impl::storage<deep::core::detail::variant_impl::get_destructor_availability<T...>(), 0, T...>;

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE base_t
{
    using v_index = deep::core::detail::variant_impl::variant_index<T...>;

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS explicit constexpr base_t(deep::core::detail::variant_impl::valueless_t v) noexcept
        : storage_(v),
          index_(v_index::npos_value)
    {
    }

    template <std::size_t N, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit constexpr base_t(deep::core::in_place_index_t<N> ip, Args &&... a)
        : storage_(ip, std::forward<Args>(a)...),
          index_(N)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr std::size_t get_index() const noexcept {
        if(this->index_ == v_index::npos_value)
            return deep::core::variant_npos();

        return this->index_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static constexpr std::size_t get_size() noexcept {
        return sizeof...(T);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool is_valueless() const noexcept {
        return this->get_index() == deep::core::variant_npos();
    }

protected:
    /*
    * Havia um bug no GCC ao utilizar ref-qualifiers e o auto no tipo de retorno.
    * Esse bug foi corrigido na versão 6.1.0
    * Detalhes aqui: https://gcc.gnu.org/bugzilla/show_bug.cgi?id=60943
    */
#if defined(DEEP_COMPILER_GCC) && DEEP_COMPILER_VERSION < DEEP_COMPILER_MAKEVERSION(6, 1, 0)
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr base_t &as_base() & noexcept { return *this; }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr base_t &&as_base() && noexcept { return std::move(*this); }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const base_t &as_base() const & noexcept { return *this; }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const base_t &&as_base() const && noexcept { return std::move(*this); }
#else
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr auto &as_base() & noexcept { return *this; }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr auto &&as_base() && noexcept { return std::move(*this); }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr auto &as_base() const & noexcept { return *this; }
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr auto &&as_base() const && noexcept { return std::move(*this); }
#endif

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr void set_index(std::size_t new_index) noexcept {
        if(new_index == deep::core::variant_npos())
            this->index_ = v_index::npos_value;
        else
            this->index_ = new_index;
    }

private:
    friend deep::core::detail::variant_impl::base_acessor;

    deep::core::detail::variant_impl::storage_t<0, T...> storage_;
    typename v_index::type index_;
};


template <deep::core::detail::variant_impl::special_member_avaiability DestructorAvailability, typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructor;

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructor<deep::core::detail::variant_impl::special_member_avaiability::unavailable, T...>
    : public deep::core::detail::variant_impl::base_t<T...>
{
    using base_type = deep::core::detail::variant_impl::base_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(const destructor &) = default;
    ~destructor() = delete;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(const destructor &) = default;

protected:
    void do_destroy() noexcept = delete;
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructor<deep::core::detail::variant_impl::special_member_avaiability::available, T...>
    : public deep::core::detail::variant_impl::base_t<T...>
{
    using base_type = deep::core::detail::variant_impl::base_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(const destructor &) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructor() {
        this->do_destroy();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(const destructor &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_destroy() noexcept {
        if(this->is_valueless())
            return;

        deep::core::detail::variant_impl::variant_base_visitor::visit_alternative([](auto &alt) noexcept {
                                                                                      using alternative_type = deep::core::remove_cvref_t<decltype(alt)>;
                                                                                      alt.~alternative_type();
                                                                                  }, *this);

        this->set_index(deep::core::variant_npos());
    }
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE destructor<deep::core::detail::variant_impl::special_member_avaiability::trivially_available, T...>
    : public deep::core::detail::variant_impl::base_t<T...>
{
    using base_type = deep::core::detail::variant_impl::base_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor(const destructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~destructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(destructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS destructor &operator=(const destructor &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_destroy() noexcept {
        this->set_index(deep::core::variant_npos());
    }
};

template <typename... T>
using destructor_t = deep::core::detail::variant_impl::destructor<deep::core::detail::variant_impl::get_destructor_availability<T...>(), T...>;

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE constructor_t : public deep::core::detail::variant_impl::destructor_t<T...>
{
    using base_type = deep::core::detail::variant_impl::destructor_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t(constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t(const constructor_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~constructor_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t &operator=(constructor_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constructor_t &operator=(const constructor_t &) = default;

protected:
    template <std::size_t I, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto &do_construct_alternative(Args &&... a) {
        auto &r = constructor_t::do_construct_alternative_impl(deep::core::detail::variant_impl::base_acessor::get_alternative<I>(*this), std::forward<Args>(a)...);

        this->set_index(I);

        return r;
    }

    template <typename O>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void do_generic_construct(O &&other) {
        this->do_destroy();

        if(!other.is_valueless()) {
            deep::core::detail::variant_impl::variant_base_visitor::visit_alternative_at(
                other.get_index(),
                [](auto &this_alt, auto &&other_alt) {
                    constructor_t::do_construct_alternative_impl(this_alt, std::forward<decltype(other_alt)>(other_alt).value_);
                },
                *this,
                std::forward<O>(other));

            this->set_index(other.get_index());
        }
    }

private:
    template <std::size_t I, typename Value, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE static auto &do_construct_alternative_impl(deep::core::detail::variant_impl::alternative<I, Value> &alt, Args &&... a) {
        ::new (static_cast<void *>(std::addressof(alt))) std::remove_reference_t<decltype(alt)>(deep::core::in_place_t(), std::forward<Args>(a)...);
        return alt.value_;
    }
};

template <deep::core::detail::variant_impl::special_member_avaiability MoveConstructorAvailability, typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor;

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor<deep::core::detail::variant_impl::special_member_avaiability::unavailable, T...>
    : public deep::core::detail::variant_impl::constructor_t<T...>
{
    using base_type = deep::core::detail::variant_impl::constructor_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor() = default;
    move_constructor(move_constructor &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(const move_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(const move_constructor &) = default;
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor<deep::core::detail::variant_impl::special_member_avaiability::available, T...>
    : public deep::core::detail::variant_impl::constructor_t<T...>
{
    using base_type = deep::core::detail::variant_impl::constructor_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(move_constructor &&other) noexcept(deep::core::conjunction<std::is_nothrow_move_constructible<T>...>::value)
        : base_type(deep::core::detail::variant_impl::valueless_t())
    {
        this->do_generic_construct(std::move(other));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(const move_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(const move_constructor &) = default;
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_constructor<deep::core::detail::variant_impl::special_member_avaiability::trivially_available, T...>
    : public deep::core::detail::variant_impl::constructor_t<T...>
{
    using base_type = deep::core::detail::variant_impl::constructor_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor(const move_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(move_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_constructor &operator=(const move_constructor &) = default;
};

template <typename... T>
using move_constructor_t = deep::core::detail::variant_impl::move_constructor<deep::core::detail::variant_impl::get_move_constructor_availability<T...>(), T...>;

template <deep::core::detail::variant_impl::special_member_avaiability CopyConstructorAvailability, typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor;

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor<deep::core::detail::variant_impl::special_member_avaiability::unavailable, T...>
    : public deep::core::detail::variant_impl::move_constructor_t<T...>
{
    using base_type = deep::core::detail::variant_impl::move_constructor_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(copy_constructor &&) = default;
    copy_constructor(const copy_constructor &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(const copy_constructor &) = default;
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor<deep::core::detail::variant_impl::special_member_avaiability::available, T...>
    : public deep::core::detail::variant_impl::move_constructor_t<T...>
{
    using base_type = deep::core::detail::variant_impl::move_constructor_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(copy_constructor &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(const copy_constructor &other) noexcept(deep::core::conjunction<std::is_nothrow_copy_constructible<T>...>::value)
        : base_type(deep::core::detail::variant_impl::valueless_t())
    {
        this->do_generic_construct(std::move(other));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(const copy_constructor &) = default;
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_constructor<deep::core::detail::variant_impl::special_member_avaiability::trivially_available, T...>
    : public deep::core::detail::variant_impl::move_constructor_t<T...>
{
    using base_type = deep::core::detail::variant_impl::move_constructor_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor(const copy_constructor &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_constructor() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(copy_constructor &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_constructor &operator=(const copy_constructor &) = default;
};

template <typename... T>
using copy_constructor_t = deep::core::detail::variant_impl::copy_constructor<deep::core::detail::variant_impl::get_copy_constructor_availability<T...>(), T...>;

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE assignment_t : public deep::core::detail::variant_impl::copy_constructor_t<T...>
{
    using base_type = deep::core::detail::variant_impl::copy_constructor_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t(assignment_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t(const assignment_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~assignment_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t &operator=(assignment_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS assignment_t &operator=(const assignment_t &) = default;

protected:
    template <std::size_t I, typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE auto &do_emplace_alternative(Args &&... a) {
        this->do_destroy();
        return this->template do_construct_alternative<I>(std::forward<Args>(a)...);
    }

    template <std::size_t I, typename Arg>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void do_assign_alternative(Arg &&a) {
        this->do_assign_alternative_impl(deep::core::detail::variant_impl::base_acessor::get_alternative<I>(*this), std::forward<Arg>(a));
    }

    template <typename O>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void do_generic_assign(O &&other) {
        if(other.is_valueless()) {
            if(!this->is_valueless())
                this->do_destroy();
        } else {
            deep::core::detail::variant_impl::variant_base_visitor::visit_alternative_at(
                other.get_index(),
                [this](auto &this_alt, auto &&other_alt) {
                    this->do_assign_alternative_impl(this_alt, std::forward<decltype(other_alt)>(other_alt).value_);
                },
                *this,
                std::forward<O>(other));
        }
    }

private:
    template <std::size_t I, typename Value, typename Arg>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void do_assign_alternative_impl(deep::core::detail::variant_impl::alternative<I, Value> &alt, Arg &&a) {
        if(this->get_index() == I) {
            alt.value_ = std::forward<Arg>(a);
        } else {
            if(std::is_nothrow_constructible<Value, Arg>::value || !std::is_nothrow_move_constructible<Value>::value)
                this->do_emplace_alternative<I>(std::forward<Arg>(a));
            else
                this->do_emplace_alternative<I>(Value(std::forward<Arg>(a)));
        }
    }
};

template <deep::core::detail::variant_impl::special_member_avaiability MoveAssignmentAvailability, typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assignment;

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assignment<deep::core::detail::variant_impl::special_member_avaiability::unavailable, T...>
    : public deep::core::detail::variant_impl::assignment_t<T...>
{
    using base_type = deep::core::detail::variant_impl::assignment_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment(move_assignment &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment(const move_assignment &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assignment() = default;

    move_assignment &operator=(move_assignment &&) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment &operator=(const move_assignment &) = default;
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assignment<deep::core::detail::variant_impl::special_member_avaiability::available, T...>
    : public deep::core::detail::variant_impl::assignment_t<T...>
{
    using base_type = deep::core::detail::variant_impl::assignment_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment(move_assignment &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment(const move_assignment &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assignment() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment &operator=(move_assignment &&other) noexcept(deep::core::conjunction<std::is_nothrow_move_constructible<T>..., std::is_nothrow_move_assignable<T>...>::value) {
        this->do_generic_assign(std::move(other));
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment &operator=(const move_assignment &) = default;
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE move_assignment<deep::core::detail::variant_impl::special_member_avaiability::trivially_available, T...>
    : public deep::core::detail::variant_impl::assignment_t<T...>
{
    using base_type = deep::core::detail::variant_impl::assignment_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment(move_assignment &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment(const move_assignment &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~move_assignment() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment &operator=(move_assignment &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS move_assignment &operator=(const move_assignment &) = default;
};

template <typename... T>
using move_assignment_t = deep::core::detail::variant_impl::move_assignment<deep::core::detail::variant_impl::get_move_assignment_availability<T...>(), T...>;

template <deep::core::detail::variant_impl::special_member_avaiability CopyAssignmentAvailability, typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assignment;

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assignment<deep::core::detail::variant_impl::special_member_avaiability::unavailable, T...>
    : public deep::core::detail::variant_impl::move_assignment_t<T...>
{
    using base_type = deep::core::detail::variant_impl::move_assignment_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment(copy_assignment &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment(const copy_assignment &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_assignment() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment &operator=(copy_assignment &&) = default;
    copy_assignment &operator=(const copy_assignment &) = delete;
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assignment<deep::core::detail::variant_impl::special_member_avaiability::available, T...>
    : public deep::core::detail::variant_impl::move_assignment_t<T...>
{
    using base_type = deep::core::detail::variant_impl::move_assignment_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment(copy_assignment &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment(const copy_assignment &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_assignment() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment &operator=(copy_assignment &&) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment &operator=(const copy_assignment &other) noexcept(deep::core::conjunction<std::is_nothrow_copy_constructible<T>..., std::is_nothrow_copy_assignable<T>...>::value) {
        this->do_generic_assign(other);
        return *this;
    }
};

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE copy_assignment<deep::core::detail::variant_impl::special_member_avaiability::trivially_available, T...>
    : public deep::core::detail::variant_impl::move_assignment_t<T...>
{
    using base_type = deep::core::detail::variant_impl::move_assignment_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment(copy_assignment &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment(const copy_assignment &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~copy_assignment() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment &operator=(copy_assignment &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS copy_assignment &operator=(const copy_assignment &) = default;
};

template <typename... T>
using copy_assignment_t = deep::core::detail::variant_impl::copy_assignment<deep::core::detail::variant_impl::get_copy_assignment_availability<T...>(), T...>;

template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE swap_t : public deep::core::detail::variant_impl::copy_assignment_t<T...>
{
    using base_type = deep::core::detail::variant_impl::copy_assignment_t<T...>;

public:
    using base_type::base_type;
    using base_type::operator=;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_t() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_t(swap_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_t(const swap_t &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~swap_t() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_t &operator=(swap_t &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS swap_t &operator=(const swap_t &) = default;

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void do_swap(swap_t &other) {
        if(this->is_valueless() && other.is_valueless())
            return;

        if(this->get_index() == other.get_index()) {
            deep::core::detail::variant_impl::variant_base_visitor::visit_alternative_at(
                this->get_index(),
                [](auto &this_alt, auto &other_alt) {
                    using std::swap;
                    swap(this_alt.value_, other_alt.value_);
                },
                *this,
                other);
        } else {
            swap_t *p1;
            swap_t *p2;

            if(!this->may_throw_on_move_construct() && other.may_throw_on_move_construct()) {
                p1 = std::addressof(other);
                p2 = this;
            } else {
                p1 = this;
                p2 = std::addressof(other);
            }

            swap_t tmp(std::move(*p2));

            try {
                p2->do_generic_construct(std::move(*p1));
            } catch(...) {
                if(!tmp.may_throw_on_move_construct())
                    p2->do_generic_construct(std::move(tmp));

                throw;
            }

            p1->do_generic_construct(std::move(tmp));
        }
    }

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool may_throw_on_move_construct() const noexcept {
        constexpr bool is_nothrow[] = {std::is_nothrow_move_constructible<T>::value...};
        return !this->is_valueless() && !is_nothrow[this->get_index()];
    }
};

} /* variant_impl */
} /* detail */

/* [C++17]: std::variant_size */
template <typename T> struct variant_size;
template <typename T> struct variant_size<const T> : deep::core::variant_size<T> {};
template <typename T> struct variant_size<volatile T> : deep::core::variant_size<T> {};
template <typename T> struct variant_size<const volatile T> : deep::core::variant_size<T> {};

template <typename... T>
struct variant_size<deep::core::variant<T...>> : std::integral_constant<std::size_t, sizeof...(T)> {};

/* [C++17]: std::variant_alternative */
template <std::size_t I, typename T> struct variant_alternative;

template <std::size_t I, typename T>
struct variant_alternative<I, const T> {
    using type = std::add_const_t<typename deep::core::variant_alternative<I, T>::type>;
};

template <std::size_t I, typename T>
struct variant_alternative<I, volatile T> {
    using type = std::add_volatile_t<typename deep::core::variant_alternative<I, T>::type>;
};

template <std::size_t I, typename T>
struct variant_alternative<I, const volatile T> {
    using type = std::add_cv_t<typename deep::core::variant_alternative<I, T>::type>;
};

template <std::size_t I, typename... T>
struct variant_alternative<I, deep::core::variant<T...>> {
    static_assert(I < sizeof...(T), "Index out of bounds in deep::core::variant_alternative");
    using type = typename deep::core::detail::variant_impl::alternative_impl<I, 0, T...>::type;
};

template <std::size_t I, typename T>
using variant_alternative_t = typename deep::core::variant_alternative<I, T>::type;

/* [C++17]: std::monostate */
struct DEEPBASE_CORE_VISIBILITY_HIDDEN monostate {};

DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr inline bool operator==(deep::core::monostate, deep::core::monostate) noexcept { return true; }
DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr inline bool operator!=(deep::core::monostate, deep::core::monostate) noexcept { return false; }
DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr inline bool operator<(deep::core::monostate, deep::core::monostate) noexcept { return false; }
DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr inline bool operator>(deep::core::monostate, deep::core::monostate) noexcept { return false; }
DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr inline bool operator<=(deep::core::monostate, deep::core::monostate) noexcept { return true; }
DEEPBASE_CORE_VISIBILITY_HIDDEN constexpr inline bool operator>=(deep::core::monostate, deep::core::monostate) noexcept { return true; }

/* [C++17]: std::variant */
template <typename... T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE variant : private deep::core::detail::variant_impl::swap_t<T...>
{
    static_assert(sizeof...(T) >= 1, "variant must consist of at least one alternative.");
    static_assert(!deep::core::disjunction<std::is_void<T>...>::value, "variant can not have a void type as an alternative.");
    static_assert(!deep::core::disjunction<std::is_array<T>...>::value, "variant cannot have an array type as an alternative.");
    static_assert(!deep::core::disjunction<std::is_reference<T>...>::value, "variant cannot have a reference type as an alternative.");

    using base_type = deep::core::detail::variant_impl::swap_t<T...>;
    using first_type = deep::core::variant_alternative_t<0, variant>;

public:
    template <
        typename Dummy = void,
        typename deep::core::detail::variant_impl::delay_evaluation<
            std::enable_if<
                std::is_default_constructible<typename variant::first_type>::value,
                int
            >,
            Dummy
        >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr variant() noexcept(std::is_nothrow_default_constructible<typename variant::first_type>::value)
        : base_type(deep::core::in_place_index_t<0>())
    {
    }

    template <
        typename U,
        std::enable_if_t<!std::is_same<deep::core::remove_cvref_t<U>, variant>::value, int> = 0,
        std::enable_if_t<!deep::core::detail::variant_impl::is_in_place_index<U>::value, int> = 0,
        std::enable_if_t<!deep::core::detail::variant_impl::is_in_place_type<U>::value, int> = 0,
        typename AlternativeType = deep::core::detail::variant_impl::best_conversion_match_t<U, variant>,
        std::size_t AlternativeIndex = deep::core::detail::variant_impl::find_unambiguous_index<AlternativeType, variant>::value,
        std::enable_if_t<std::is_constructible<AlternativeType, U>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr variant(U &&u) noexcept(std::is_nothrow_constructible<AlternativeType, U>::value)
        : base_type(deep::core::in_place_index_t<AlternativeIndex>(), std::forward<U>(u))
    {
    }

    template <
        typename U,
        typename... Args,
        std::size_t AlternativeIndex = deep::core::detail::variant_impl::find_unambiguous_index<U, variant>::value,
        std::enable_if_t<std::is_constructible<U, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit variant(deep::core::in_place_type_t<U>, Args &&... a) noexcept(std::is_nothrow_constructible<U, Args...>::value)
        : base_type(deep::core::in_place_index_t<AlternativeIndex>(), std::forward<Args>(a)...)
    {
    }

    template <
        typename U,
        typename L,
        typename... Args,
        std::size_t AlternativeIndex = deep::core::detail::variant_impl::find_unambiguous_index<U, variant>::value,
        std::enable_if_t<std::is_constructible<U, std::initializer_list<L> &, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit variant(deep::core::in_place_type_t<U>, std::initializer_list<L> il, Args &&... a) noexcept(std::is_nothrow_constructible<U, std::initializer_list<L> &, Args...>::value)
        : base_type(deep::core::in_place_index_t<AlternativeIndex>(), il, std::forward<Args>(a)...)
    {
    }

    template <
        std::size_t I,
        typename... Args,
        std::enable_if_t<(I < sizeof...(T)), int> = 0,
        typename AlternativeType = deep::core::variant_alternative_t<I, variant>,
        std::enable_if_t<std::is_constructible<AlternativeType, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit variant(deep::core::in_place_index_t<I> ip, Args &&... a) noexcept(std::is_nothrow_constructible<AlternativeType, Args...>::value)
        : base_type(ip, std::forward<Args>(a)...)
    {
    }

    template <
        std::size_t I,
        typename L,
        typename... Args,
        std::enable_if_t<(I < sizeof...(T)), int> = 0,
        typename AlternativeType = deep::core::variant_alternative_t<I, variant>,
        std::enable_if_t<std::is_constructible<AlternativeType, std::initializer_list<L> &, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit variant(deep::core::in_place_index_t<I> ip, std::initializer_list<L> il, Args &&... a) noexcept(std::is_nothrow_constructible<AlternativeType, std::initializer_list<L> &, Args...>::value)
        : base_type(ip, il, std::forward<Args>(a)...)
    {
    }


    template <
        typename Dummy = void,
        typename deep::core::detail::variant_impl::delay_evaluation<
            std::enable_if<
                deep::core::conjunction<std::is_move_constructible<T>...>::value,
                int
            >,
            Dummy
        >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr variant(variant &&other) noexcept(deep::core::conjunction<std::is_nothrow_move_constructible<T>...>::value)
        : base_type(std::move(other))
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS variant(const variant &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~variant() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr bool valueless_by_exception() const noexcept {
        return this->is_valueless();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr std::size_t index() const noexcept {
        return this->get_index();
    }

    template <
        typename U,
        typename... Args,
        std::enable_if_t<std::is_constructible<U, Args...>::value, int> = 0,
        std::size_t AlternativeIndex = deep::core::detail::variant_impl::find_unambiguous_index<U, variant>::value
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE U &emplace(Args &&... a)
    {
        return this->emplace<AlternativeIndex>(std::forward<Args>(a)...);
    }

    template <
        typename U,
        typename L,
        typename... Args,
        std::enable_if_t<std::is_constructible<U, std::initializer_list<L> &, Args...>::value, int> = 0,
        std::size_t AlternativeIndex = deep::core::detail::variant_impl::find_unambiguous_index<U, variant>::value
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE U &emplace(std::initializer_list<L> il, Args &&... a)
    {
        return this->emplace<AlternativeIndex>(il, std::forward<Args>(a)...);
    }

    template <
        std::size_t I,
        typename... Args,
        std::enable_if_t<(I < sizeof...(T)), int> = 0,
        typename AlternativeType = deep::core::variant_alternative_t<I, variant>,
        std::enable_if_t<std::is_constructible<AlternativeType, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE AlternativeType &emplace(Args &&... a) {
        return this->template do_emplace_alternative<I>(std::forward<Args>(a)...);
    }

    template <
        std::size_t I,
        typename L,
        typename... Args,
        std::enable_if_t<(I < sizeof...(T)), int> = 0,
        typename AlternativeType = deep::core::variant_alternative_t<I, variant>,
        std::enable_if_t<std::is_constructible<AlternativeType, std::initializer_list<L> &, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE AlternativeType &emplace(std::initializer_list<L> il, Args &&... a) {
        return this->template do_emplace_alternative<I>(il, std::forward<Args>(a)...);
    }

    template <
        typename Dummy = void,
        typename deep::core::detail::variant_impl::delay_evaluation<
            std::enable_if<
                deep::core::conjunction<deep::core::is_swappable<T>..., std::is_move_constructible<T>...>::value,
                int
            >,
            Dummy
        >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void swap(variant &other) noexcept(deep::core::conjunction<deep::core::is_nothrow_swappable<T>..., std::is_nothrow_move_constructible<T>...>::value) {
        this->do_swap(other);
    }

    template <
        typename U,
        std::enable_if_t<!std::is_same<deep::core::remove_cvref_t<U>, variant>::value, int> = 0,
        typename AlternativeType = deep::core::detail::variant_impl::best_conversion_match_t<U, variant>,
        std::size_t AlternativeIndex = deep::core::detail::variant_impl::find_unambiguous_index<AlternativeType, variant>::value,
        std::enable_if_t<std::is_assignable<AlternativeType &, U>::value && std::is_constructible<AlternativeType, U>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE variant &operator=(U &&u) noexcept(std::is_nothrow_assignable<AlternativeType &, U>::value && std::is_nothrow_constructible<AlternativeType, U>::value) {
        this->template do_assign_alternative<AlternativeIndex>(std::forward<U>(u));
        return *this;
    }


    template <
        typename Dummy = void,
        typename deep::core::detail::variant_impl::delay_evaluation<
            std::enable_if<
                deep::core::conjunction<std::is_move_constructible<T>..., std::is_move_assignable<T>...>::value,
                int
            >,
            Dummy
        >::type = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE variant &operator=(variant &&other) noexcept(deep::core::conjunction<std::is_nothrow_move_constructible<T>..., std::is_nothrow_move_assignable<T>...>::value) {
        this->base_type::operator=(std::move(other));
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS variant &operator=(const variant &) = default;

private:
    friend deep::core::detail::variant_impl::variant_visitor;
    friend deep::core::detail::variant_impl::variant_acessor;
};

template <typename Visitor, typename... Variants>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr decltype(auto) visit(Visitor &&vis, Variants &&... vars)
{
    bool array_is_valueless[] = {vars.valueless_by_exception()...};

    for(bool is_valueless : array_is_valueless) {
        if(is_valueless)
            deep::core::show_message_and_exit("[deep::core::visit]: Valueless variant found", 1);
    }

    return deep::core::detail::variant_impl::variant_visitor::visit_value(std::forward<Visitor>(vis), std::forward<Variants>(vars)...);
}

/* [C++17]: std::holds_alternative */
template <typename T, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool holds_alternative(const deep::core::variant<Alternatives...> &var) noexcept
{
    return deep::core::detail::variant_impl::find_unambiguous_index<T, deep::core::variant<Alternatives...>>::value == var.index();
}

/* [C++17]: std::get(std::variant) */
template <std::size_t I, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr deep::core::variant_alternative_t<I, deep::core::variant<Alternatives...>> &get(deep::core::variant<Alternatives...> &var)
{
    static_assert(I < sizeof...(Alternatives), "Index out of bounds in deep::core::get(deep::core::variant)");
    return deep::core::detail::variant_impl::get_impl<I>(var);
}

template <std::size_t I, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr deep::core::variant_alternative_t<I, deep::core::variant<Alternatives...>> &&get(deep::core::variant<Alternatives...> &&var)
{
    static_assert(I < sizeof...(Alternatives), "Index out of bounds in deep::core::get(deep::core::variant)");
    return deep::core::detail::variant_impl::get_impl<I>(std::move(var));
}

template <std::size_t I, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr const deep::core::variant_alternative_t<I, deep::core::variant<Alternatives...>> &get(const deep::core::variant<Alternatives...> &var)
{
    static_assert(I < sizeof...(Alternatives), "Index out of bounds in deep::core::get(deep::core::variant)");
    return deep::core::detail::variant_impl::get_impl<I>(var);
}

template <std::size_t I, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr const deep::core::variant_alternative_t<I, deep::core::variant<Alternatives...>> &&get(const deep::core::variant<Alternatives...> &&var)
{
    static_assert(I < sizeof...(Alternatives), "Index out of bounds in deep::core::get(deep::core::variant)");
    return deep::core::detail::variant_impl::get_impl<I>(std::move(var));
}

template <typename T, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr T &get(deep::core::variant<Alternatives...> &var)
{
    return deep::core::get<deep::core::detail::variant_impl::find_unambiguous_index<T, deep::core::variant<Alternatives...>>::value>(var);
}

template <typename T, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr T &&get(deep::core::variant<Alternatives...> &&var)
{
    return deep::core::get<deep::core::detail::variant_impl::find_unambiguous_index<T, deep::core::variant<Alternatives...>>::value>(std::move(var));
}

template <typename T, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr const T &get(const deep::core::variant<Alternatives...> &var)
{
    return deep::core::get<deep::core::detail::variant_impl::find_unambiguous_index<T, deep::core::variant<Alternatives...>>::value>(var);
}

template <typename T, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr const T &&get(const deep::core::variant<Alternatives...> &&var)
{
    return deep::core::get<deep::core::detail::variant_impl::find_unambiguous_index<T, deep::core::variant<Alternatives...>>::value>(std::move(var));
}

/* [C++17]: std::get_if */
template <std::size_t I, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr std::add_pointer_t<deep::core::variant_alternative_t<I, deep::core::variant<Alternatives...>>> get_if(deep::core::variant<Alternatives...> *var) noexcept
{
    static_assert(I < sizeof...(Alternatives), "Index out of bounds in deep::core::get_if");
    return deep::core::detail::variant_impl::get_if_impl<I>(var);
}

template <std::size_t I, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr std::add_pointer_t<const deep::core::variant_alternative_t<I, deep::core::variant<Alternatives...>>> get_if(const deep::core::variant<Alternatives...> *var) noexcept
{
    static_assert(I < sizeof...(Alternatives), "Index out of bounds in deep::core::get_if");
    return deep::core::detail::variant_impl::get_if_impl<I>(var);
}

template <typename T, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr std::add_pointer_t<T> get_if(deep::core::variant<Alternatives...> *var) noexcept
{
    return deep::core::get_if<deep::core::detail::variant_impl::find_unambiguous_index<T, deep::core::variant<Alternatives...>>::value>(var);
}

template <typename T, typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr std::add_pointer_t<const T> get_if(const deep::core::variant<Alternatives...> *var) noexcept
{
    return deep::core::get_if<deep::core::detail::variant_impl::find_unambiguous_index<T, deep::core::variant<Alternatives...>>::value>(var);
}

template <typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator==(const deep::core::variant<Alternatives...> &a, const deep::core::variant<Alternatives...> &b)
{
    if(a.index() != b.index())
        return false;

    if(a.valueless_by_exception())
        return true;

    return deep::core::detail::variant_impl::variant_visitor::visit_value_at(a.index(), std::equal_to<>{}, a, b);
}

template <typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator!=(const deep::core::variant<Alternatives...> &a, const deep::core::variant<Alternatives...> &b)
{
    if(a.index() != b.index())
        return true;

    if(a.valueless_by_exception())
        return false;

    return deep::core::detail::variant_impl::variant_visitor::visit_value_at(a.index(), std::not_equal_to<>{}, a, b);
}

template <typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator<(const deep::core::variant<Alternatives...> &a, const deep::core::variant<Alternatives...> &b)
{
    if(b.valueless_by_exception())
        return false;

    if(a.valueless_by_exception())
        return true;

    if(a.index() != b.index())
        return a.index() < b.index();

    return deep::core::detail::variant_impl::variant_visitor::visit_value_at(a.index(), std::less<>{}, a, b);
}

template <typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator>(const deep::core::variant<Alternatives...> &a, const deep::core::variant<Alternatives...> &b)
{
    if(b.valueless_by_exception())
        return true;

    if(a.valueless_by_exception())
        return false;

    if(a.index() != b.index())
        return a.index() > b.index();

    return deep::core::detail::variant_impl::variant_visitor::visit_value_at(a.index(), std::greater<>{}, a, b);
}

template <typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator<=(const deep::core::variant<Alternatives...> &a, const deep::core::variant<Alternatives...> &b)
{
    if(a.valueless_by_exception())
        return true;

    if(b.valueless_by_exception())
        return false;

    if(a.index() == b.index())
        return deep::core::detail::variant_impl::variant_visitor::visit_value_at(a.index(), std::less_equal<>{}, a, b);

    return a.index() < b.index();
}

template <typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE constexpr bool operator>=(const deep::core::variant<Alternatives...> &a, const deep::core::variant<Alternatives...> &b)
{
    if(b.valueless_by_exception())
        return true;

    if(a.valueless_by_exception())
        return false;

    if(a.index() == b.index())
        return deep::core::detail::variant_impl::variant_visitor::visit_value_at(a.index(), std::greater_equal<>{}, a, b);

    return a.index() > b.index();
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace std {

template <typename... Alternatives>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline void swap(const deep::core::variant<Alternatives...> &a, const deep::core::variant<Alternatives...> &b) noexcept(noexcept(a.swap(b)))
{
    a.swap(b);
}

template <>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN hash<deep::core::monostate> {
    using argument_type = deep::core::monostate;
    using result_type = std::size_t;

    inline result_type operator()(const argument_type &) const noexcept {
        return 98126260;
    }
};

template <typename... Alternatives>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE hash<deep::core::variant<Alternatives...>> : public deep::core::detail::variant_impl::hash_impl_t<Alternatives...>
{
};

} /* std */

#endif /* DEEP_CORE_VARIANT_HPP_INCLUDED */
