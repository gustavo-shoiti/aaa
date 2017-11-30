#ifndef __DEEPFW_CORE_META_TREE_HPP_INCLUDED
#define __DEEPFW_CORE_META_TREE_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <type_traits>
#include <tuple>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

template <typename... SubNodes> class meta_tree;
template <typename ValueType, typename... SubNodes> class meta_node;

namespace detail {
namespace meta_tree_helpers {

struct no_data {};

template <typename... T> struct is_leaf_node_impl : std::integral_constant<bool, (sizeof...(T) < 2)> {};
template <typename... T> struct is_leaf_node_impl<deepfw::core::meta_tree<T...>> : std::false_type {};

template <typename T> struct ensure_correct_node_type {
    using type = deepfw::core::meta_node<T>;
};

template <typename... T> struct ensure_correct_node_type<deepfw::core::meta_node<T...>> {
    using type = deepfw::core::meta_node<T...>;
};

template <typename... T> struct ensure_correct_node_type<deepfw::core::meta_tree<T...>> {};

template <typename> struct for_each_type_impl;

template <std::size_t N, std::size_t... I>
struct for_each_type_impl<std::index_sequence<N, I...>>
{
    template <typename Func, typename... T>
    static constexpr decltype(auto) run(const std::tuple<T...> &data, Func &&f) {
        f(std::get<N>(data));
        return deepfw::core::detail::meta_tree_helpers::for_each_type_impl<std::index_sequence<I...>>::run(data, std::forward<Func>(f));
    }
};

template <std::size_t N>
struct for_each_type_impl<std::index_sequence<N>>
{
    template <typename Func, typename... T>
    static constexpr decltype(auto) run(const std::tuple<T...> &data, Func &&f) {
        return f(std::get<N>(data));
    }
};

template <typename Func>
inline constexpr void for_each_type(const deepfw::core::detail::meta_tree_helpers::no_data &, Func &&) noexcept
{
}

template <typename Func, typename... T>
inline constexpr decltype(auto) for_each_type(const std::tuple<T...> &data, Func &&f)
{
    return deepfw::core::detail::meta_tree_helpers::for_each_type_impl<std::make_index_sequence<sizeof...(T)>>::run(data, std::forward<Func>(f));
}

} /* meta_tree_helpers */

template <typename... T>
class meta_node_base
{
    using this_type = deepfw::core::detail::meta_node_base<T...>;
    using data_type = std::conditional_t<sizeof...(T) == 0, deepfw::core::detail::meta_tree_helpers::no_data, std::tuple<T...>>;

public:
    constexpr meta_node_base() noexcept {}

    static constexpr bool is_leaf() noexcept {
        return sizeof...(T) == 0;
    }

    template <std::size_t N>
    constexpr auto get_child() const {
        return std::get<N>(this->data_);
    }

    static constexpr std::size_t get_child_count() noexcept {
        return sizeof...(T);
    }

protected:
    template <typename U>
    constexpr auto add_node_impl(U &&value) const & {
        return this_type::merge_and_construct(this->data_,
                                              std::make_tuple(typename deepfw::core::detail::meta_tree_helpers::ensure_correct_node_type<
                                                                           std::decay_t<U>
                                                                       >::type{std::forward<U>(value)}));
    }

    template <typename U, typename... S>
    constexpr auto add_node_impl(U &&value, deepfw::core::meta_tree<S...> &&sub) const & {
        return this_type::merge_and_construct(this->data_,
                                              std::make_tuple(deepfw::core::detail::meta_tree_helpers::ensure_correct_node_type<
                                                                  std::decay_t<U>
                                                              >::type::construct(std::forward<U>(value), std::move(sub))));
    }

    template <typename U>
    constexpr auto add_node_impl(U &&value) && {
        return this_type::merge_and_construct(std::move(this->data_),
                                              std::make_tuple(typename deepfw::core::detail::meta_tree_helpers::ensure_correct_node_type<
                                                                           std::decay_t<U>
                                                                       >::type{std::forward<U>(value)}));
    }

    template <typename U, typename... S>
    constexpr auto add_node_impl(U &&value, deepfw::core::meta_tree<S...> &&sub) && {
        return this_type::merge_and_construct(std::move(this->data_),
                                              std::make_tuple(deepfw::core::detail::meta_tree_helpers::ensure_correct_node_type<
                                                                  std::decay_t<U>
                                                              >::type::construct(std::forward<U>(value), std::move(sub))));
    }

    template <typename Func>
    constexpr decltype(auto) traverse_impl(Func &&f) const {
        return deepfw::core::detail::meta_tree_helpers::for_each_type(this->data_, std::forward<Func>(f));
    }

private:
    template <typename...>
    friend class deepfw::core::detail::meta_node_base;

    template <typename... U, typename = std::enable_if_t<std::is_constructible<data_type, U&&...>::value>>
    explicit constexpr meta_node_base(U &&... args)
        : data_{std::forward<U>(args)...}
    {
    }

    template <typename Tuple, std::size_t... I>
    static constexpr auto merge_and_construct_impl(Tuple &&tup, std::index_sequence<I...>) {
        return deepfw::core::detail::meta_node_base<std::tuple_element_t<I, std::decay_t<Tuple>>...>{std::get<I>(std::forward<Tuple>(tup))...};
    }

    template <typename TupleA, std::size_t... IA, typename TupleB, std::size_t... IB>
    static constexpr auto merge_and_construct_impl(TupleA &&tupa, std::index_sequence<IA...>, TupleB &&tupb, std::index_sequence<IB...>) {
        return deepfw::core::detail::meta_node_base<std::tuple_element_t<IA, std::decay_t<TupleA>>...,
                                                    std::tuple_element_t<IB, std::decay_t<TupleB>>...>{std::get<IA>(std::forward<TupleA>(tupa))...,
                                                                                                       std::get<IB>(std::forward<TupleB>(tupb))...};
    }

    template <typename Tuple>
    static constexpr auto merge_and_construct(deepfw::core::detail::meta_tree_helpers::no_data, Tuple &&tup) {
        return this_type::merge_and_construct_impl(std::forward<Tuple>(tup), std::make_index_sequence<std::tuple_size<std::decay_t<Tuple>>::value>{});
    }

    template <typename TupleA, typename TupleB>
    static constexpr auto merge_and_construct(TupleA &&tupa, TupleB &&tupb) {
        return this_type::merge_and_construct_impl(std::forward<TupleA>(tupa),
                                                   std::make_index_sequence<std::tuple_size<std::decay_t<TupleA>>::value>{},
                                                   std::forward<TupleB>(tupb),
                                                   std::make_index_sequence<std::tuple_size<std::decay_t<TupleB>>::value>{});
    }

    data_type data_;
};

} /* detail */

template <typename ValueType, typename... SubNodes>
class meta_node : public deepfw::core::detail::meta_node_base<SubNodes...>
{
    using this_type = deepfw::core::meta_node<ValueType, SubNodes...>;
    using base_type = deepfw::core::detail::meta_node_base<SubNodes...>;

public:
    template <typename U, typename = std::enable_if_t<std::is_constructible<ValueType, U &&>::value && base_type::is_leaf()>>
    constexpr explicit meta_node(U &&value)
        : value_{value}
    {
    }

    template <typename U>
    constexpr auto add_node(U &&value) const & {
        return this_type::construct(this->value_, this->add_node_impl(std::forward<U>(value)));
    }

    template <typename U, typename... S>
    constexpr auto add_node(U &&value, deepfw::core::meta_tree<S...> &&sub) const & {
        return this_type::construct(this->value_, this->add_node_impl(std::forward<U>(value), std::move(sub)));
    }

    template <typename U>
    constexpr auto add_node(U &&value) && {
        ValueType tmp{std::move(this->value_)};
        return this_type::construct(std::move(tmp), std::move(*this).add_node_impl(std::forward<U>(value)));
    }

    template <typename U, typename... S>
    constexpr auto add_node(U &&value, deepfw::core::meta_tree<S...> &&sub) && {
        ValueType tmp{std::move(this->value_)};
        return this_type::construct(std::move(tmp), std::move(*this).add_node_impl(std::forward<U>(value), std::move(sub)));
    }

    constexpr auto get_value() const {
        return this->value_;
    }

    template <typename Func>
    constexpr decltype(auto) traverse(Func &&f) const {
        return this->traverse_impl(std::forward<Func>(f));
    }

private:
    template <typename, typename...>
    friend class deepfw::core::meta_node;

    template <typename...>
    friend class deepfw::core::detail::meta_node_base;

    template <typename U, typename std::enable_if_t<std::is_constructible<ValueType, U &&>::value, int> = 0>
    constexpr explicit meta_node(U &&value, base_type &&b)
        : base_type{std::move(b)},
          value_{std::forward<U>(value)}
    {
    }

    template <typename V, typename... S>
    static constexpr auto construct(V &&value, deepfw::core::detail::meta_node_base<S...> &&base) {
        return deepfw::core::meta_node<ValueType, S...>{std::forward<V>(value), std::move(base)};
    }

    ValueType value_;
};

template <typename... SubNodes>
class meta_tree : public deepfw::core::detail::meta_node_base<SubNodes...>
{
    using this_type = deepfw::core::meta_tree<SubNodes...>;
    using base_type = deepfw::core::detail::meta_node_base<SubNodes...>;

public:
    constexpr meta_tree() noexcept {}

    template <typename U>
    constexpr auto add_node(U &&value) const & {
        return this_type::construct(this->add_node_impl(std::forward<U>(value)));
    }

    template <typename U, typename... S>
    constexpr auto add_node(U &&value, deepfw::core::meta_tree<S...> &&sub) const & {
        return this_type::construct(this->add_node_impl(std::forward<U>(value), std::move(sub)));
    }

    template <typename U>
    constexpr auto add_node(U &&value) && {
        return this_type::construct(std::move(*this).add_node_impl(std::forward<U>(value)));
    }

    template <typename U, typename... S>
    constexpr auto add_node(U &&value, deepfw::core::meta_tree<S...> &&sub) && {
        return this_type::construct(std::move(*this).add_node_impl(std::forward<U>(value), std::move(sub)));
    }

    template <typename Func>
    constexpr decltype(auto) traverse(Func &&f) const {
        return this->traverse_impl(std::forward<Func>(f));
    }

private:
    template <typename...>
    friend class deepfw::core::meta_tree;

    constexpr explicit meta_tree(base_type &&b)
        : base_type{std::move(b)}
    {
    }

    template <typename... S>
    static constexpr auto construct(deepfw::core::detail::meta_node_base<S...> &&base) {
        return deepfw::core::meta_tree<S...>{std::move(base)};
    }
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_META_TREE_HPP_INCLUDED */
