#ifndef __DEEPFW_CORE_VARIANT_HPP_INCLUDED
#define __DEEPFW_CORE_VARIANT_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/type_traits.hpp"
#include "deepfw/core/utility.hpp"

#include <type_traits>
#include <functional>
#include <limits>
#include <tuple>
#include <memory>
#include <utility>
#include <array>

/*** TESTE in_place ***/
#include "deepfw/core/optional.hpp"
/*** TESTE in_place ***/

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

static constexpr std::size_t variant_npos = std::numeric_limits<std::size_t>::max();

namespace detail {

template <typename T, typename>
struct delay_evaluation : public T {};

namespace variant_detail {

enum class alternative_member_availability {
    trivially_available,
    available,
    unavailable
};

template <typename... Ts>
struct alternative_traits
{
private:
    template <typename U, template <typename> class TriviallyAvailableTrait, template <typename> class AvailableTrait>
    static constexpr deepfw::core::detail::variant_detail::alternative_member_availability get_type_member_availability() {
        if(TriviallyAvailableTrait<U>::value)
            return deepfw::core::detail::variant_detail::alternative_member_availability::trivially_available;
        else if(AvailableTrait<U>::value)
            return deepfw::core::detail::variant_detail::alternative_member_availability::available;

        return deepfw::core::detail::variant_detail::alternative_member_availability::unavailable;
    }

    static constexpr deepfw::core::detail::variant_detail::alternative_member_availability get_type_member_common_availability(std::initializer_list<deepfw::core::detail::variant_detail::alternative_member_availability> list) {
        deepfw::core::detail::variant_detail::alternative_member_availability r = deepfw::core::detail::variant_detail::alternative_member_availability::trivially_available;

        for(deepfw::core::detail::variant_detail::alternative_member_availability a : list) {
            if(static_cast<int>(a) > static_cast<int>(r))
                r = a;
        }

        return r;
    }

    static constexpr std::size_t get_index_type_number(std::size_t count) noexcept {
        if(count < std::numeric_limits<unsigned char>::max())
            return 0;

        if(count < std::numeric_limits<unsigned short>::max())
            return 1;

        if(count < std::numeric_limits<unsigned int>::max())
            return 2;

        if(count < std::numeric_limits<unsigned long>::max())
            return 3;

        return 4;
    }

public:
    using internal_variant_index_type = std::tuple_element_t<
                                            get_index_type_number(sizeof...(Ts)),
                                            std::tuple<unsigned char, unsigned short, unsigned int, unsigned long, unsigned long long>
                                        >;

    static constexpr internal_variant_index_type internal_variant_npos = std::numeric_limits<internal_variant_index_type>::max();

    static constexpr auto default_constructor_availability = get_type_member_common_availability({
              get_type_member_availability<Ts, std::is_trivially_default_constructible, std::is_default_constructible>()...
    });

    static constexpr auto copy_constructor_availability = get_type_member_common_availability({
              get_type_member_availability<Ts, std::is_trivially_copy_constructible, std::is_copy_constructible>()...
    });

    static constexpr auto move_constructor_availability = get_type_member_common_availability({
              get_type_member_availability<Ts, std::is_trivially_move_constructible, std::is_move_constructible>()...
    });

    static constexpr auto destructor_availability = get_type_member_common_availability({
              get_type_member_availability<Ts, std::is_trivially_destructible, std::is_destructible>()...
    });

    static constexpr auto copy_assignment_availability = get_type_member_common_availability({
              get_type_member_availability<Ts, std::is_trivially_copy_assignable, std::is_copy_assignable>()...
    });

    static constexpr auto move_assignment_availability = get_type_member_common_availability({
              get_type_member_availability<Ts, std::is_trivially_move_assignable, std::is_move_assignable>()...
    });
};

struct valueless_tag {};

template <std::size_t I, typename T>
struct alternative_type
{
    using value_type = T;

    template <typename... Args>
    explicit constexpr alternative_type(deepfw::core::in_place_t, Args&&... a) noexcept(std::is_nothrow_constructible<value_type, Args&&...>::value)
        : value_(std::forward<Args>(a)...)
    {
    }

    value_type value_;
};

template <std::size_t I, std::size_t N, typename T, typename... Ts> struct alternative_impl {
    using type = typename deepfw::core::detail::variant_detail::alternative_impl<I, N + 1, Ts...>::type;
};

template <std::size_t I, typename T, typename... Ts> struct alternative_impl<I, I, T, Ts...> {
    using type = T;
};

template <typename... T> struct best_alternative_impl;

template <>
struct best_alternative_impl<> {
    deepfw::core::identity<deepfw::core::detail::dummy_type> operator()(...) const;
};

template <typename T, typename... Remaining>
struct best_alternative_impl<T, Remaining...> : best_alternative_impl<Remaining...> {
    using best_alternative_impl<Remaining...>::operator();
    deepfw::core::identity<T> operator()(T) const;
};

template <typename T, typename... Alternatives>
struct best_alternative {
    using type = typename deepfw::core::invoke_result_t<deepfw::core::detail::variant_detail::best_alternative_impl<Alternatives...>, T &&>::type;
};

template <typename T, typename... Alternatives>
constexpr std::size_t get_unambiguous_index() noexcept
{
    std::size_t r = deepfw::core::variant_npos;
    constexpr bool same_array[] = {std::is_same<T, Alternatives>::value...};

    for(std::size_t i = 0; i < sizeof...(Alternatives); ++i) {
        if(same_array[i]) {
            if(r != deepfw::core::variant_npos)
                return deepfw::core::variant_npos;

            r = i;
        }
    }

    return r;
}

template <std::size_t I>
struct find_unambiguous_alternative_index_impl : std::integral_constant<std::size_t, I> {};

template <>
struct find_unambiguous_alternative_index_impl<deepfw::core::variant_npos> {};

template <typename T, typename... Alternatives>
struct find_unambiguous_alternative_index
    : deepfw::core::detail::variant_detail::find_unambiguous_alternative_index_impl<
          deepfw::core::detail::variant_detail::get_unambiguous_index<T, Alternatives...>()
      >
{
};

struct storage_acessor {
    template <typename VariantStorage>
    inline static constexpr auto &&get_alternative(std::integral_constant<std::size_t, 0>, VariantStorage &&s) {
        return std::forward<VariantStorage>(s).head_;
    }

    template <std::size_t I, typename VariantStorage>
    inline static constexpr auto &&get_alternative(std::integral_constant<std::size_t, I>, VariantStorage &&s) {
        return storage_acessor::get_alternative(std::integral_constant<std::size_t, I - 1>{}, std::forward<VariantStorage>(s).tail_);
    }
};

struct base_acessor {
    template <std::size_t I, typename VariantBase>
    inline static constexpr auto &&get_alternative(VariantBase &&b) {
        return deepfw::core::detail::variant_detail::storage_acessor::get_alternative(std::integral_constant<std::size_t, I>{}, std::forward<VariantBase>(b).data_);
    }
};

struct base_visitor
{
private:
    template <typename Dispatcher>
    inline static constexpr const Dispatcher &get_dispatcher(const Dispatcher &d) {
        return d;
    }

    template <typename T, std::size_t N, typename... I>
    inline static constexpr decltype(auto) get_dispatcher(const std::array<T, N> &elements, std::size_t idx, I... remaining_idx) {
        return base_visitor::get_dispatcher(elements[idx], remaining_idx...);
    }

    template <typename Func, typename... RemainingFunc>
    inline static constexpr auto make_functor_array(Func &&f, RemainingFunc&&... fs) {
        static_assert(deepfw::core::conjunction<std::is_same<std::decay_t<Func>, std::decay_t<RemainingFunc>>...>::value, "The visitor must have a single return type");
        return std::array<
                   std::common_type_t<
                       std::decay_t<Func>,
                       std::decay_t<RemainingFunc>...
                   >,
                   sizeof...(RemainingFunc) + 1
               >{{std::forward<Func>(f), std::forward<RemainingFunc>(fs)...}};
    }

    template <std::size_t... Is> struct dispatcher {
        template <typename Func, typename... Vs>
        inline static constexpr decltype(auto) do_dispatch(Func f, Vs... vs) {
            return deepfw::core::detail::invoke_impl::do_invoke_constexpr(
                       static_cast<Func>(f),
                       deepfw::core::detail::variant_detail::base_acessor::get_alternative<Is>(static_cast<Vs>(vs))...
                   );
        }
    };

    template <typename Func, typename... Vs, std::size_t... I>
    inline static constexpr auto make_dispatcher(std::index_sequence<I...>) {
        return base_visitor::dispatcher<I...>::template do_dispatch<Func, Vs...>;
    }

    template <std::size_t I, typename Func, typename... Vs>
    inline static constexpr auto make_diagonal_matrix_impl() {
        return base_visitor::make_dispatcher<Func, Vs...>(std::index_sequence<(deepfw::core::identity<Vs>{}, I)...>{});
    }

    template <typename Func, typename... Vs, std::size_t... Is>
    inline static constexpr auto make_diagonal_matrix_impl(std::index_sequence<Is...>) {
        return base_visitor::make_functor_array(base_visitor::make_diagonal_matrix_impl<Is, Func, Vs...>()...);
    }

    template <typename Func, typename V, typename... Vs>
    inline static constexpr auto make_diagonal_matrix() {
        constexpr std::size_t alternative_count = std::decay_t<V>::get_alternative_count();
        static_assert(deepfw::core::conjunction<std::integral_constant<bool, alternative_count == std::decay_t<Vs>::get_alternative_count()>...>::value, "");
        return base_visitor::make_diagonal_matrix_impl<Func, V, Vs...>(std::make_index_sequence<alternative_count>{});
    }

    template <typename Func, typename... Vs, std::size_t... Is>
    inline static constexpr auto make_matrix_impl(std::index_sequence<Is...> seq) {
        return base_visitor::make_dispatcher<Func, Vs...>(seq);
    }

    template <typename Func, typename... Vs, std::size_t... Is, std::size_t... Ns, typename... Ls>
    inline static constexpr auto make_matrix_impl(std::index_sequence<Is...>, std::index_sequence<Ns...>, Ls... ls) {
        return base_visitor::make_functor_array(base_visitor::make_matrix_impl<Func, Vs...>(std::index_sequence<Is..., Ns>{}, ls...)...);
    }

    template <typename Func, typename... Vs>
    inline static constexpr auto make_matrix() {
        return base_visitor::make_matrix_impl<Func, Vs...>(std::index_sequence<>{}, std::make_index_sequence<std::decay_t<Vs>::get_alternative_count()>{}...);
    }

public:
    template <typename Visitor, typename... Vs>
    inline static constexpr decltype(auto) visit_alternative_at(std::size_t idx, Visitor &&visitor, Vs&&... vs) {
        constexpr auto diagonal_matrix = base_visitor::make_diagonal_matrix<
                                             Visitor &&,
                                             decltype(std::forward<Vs>(vs).as_base())...
                                         >();

        return diagonal_matrix[idx](std::forward<Visitor>(visitor), std::forward<Vs>(vs).as_base()...);
    }

    template <typename Visitor, typename... Vs>
    inline static constexpr decltype(auto) visit_alternative(Visitor &&visitor, Vs&&... vs) {
        constexpr auto matrix = base_visitor::make_matrix<
                                    Visitor&&,
                                    decltype(std::forward<Vs>(vs).as_base())...
                                >();

        return base_visitor::get_dispatcher(matrix, vs.get_index()...)(std::forward<Visitor>(visitor), std::forward<Vs>(vs).as_base()...);
    }
};

struct variant_visitor
{
private:
    template <typename Visitor>
    struct value_visitor {
        template <typename... Alternatives>
        inline constexpr decltype(auto) operator()(Alternatives&&... alts) const {
            static_assert(deepfw::core::is_invocable<Visitor, decltype(std::forward<Alternatives>(alts).value_)...>::value, "The visitor must be exhaustive.");
            return deepfw::core::detail::invoke_impl::do_invoke_constexpr(std::forward<Visitor>(this->visitor_), std::forward<Alternatives>(alts).value_...);
        }

        Visitor &&visitor_;
    };

    template <typename Visitor>
    inline static constexpr auto make_value_visitor(Visitor &&visitor) {
        return variant_visitor::value_visitor<Visitor>{std::forward<Visitor>(visitor)};
    }

public:
    template <typename Visitor, typename... Variants>
    inline static constexpr decltype(auto) visit_alternative_at(std::size_t idx, Visitor &&visitor, Variants&&... vs) {
        return deepfw::core::detail::variant_detail::base_visitor::visit_alternative_at(idx,
                                                                                        std::forward<Visitor>(visitor),
                                                                                        std::forward<Variants>(vs).impl_...);
    }

    template <typename Visitor, typename... Variants>
    inline static constexpr decltype(auto) visit_alternative(Visitor &&visitor, Variants&&... vs) {
        return deepfw::core::detail::variant_detail::base_visitor::visit_alternative(std::forward<Visitor>(visitor),
                                                                                     std::forward<Variants>(vs).impl_...);
    }

    template <typename Visitor, typename... Variants>
    inline static constexpr decltype(auto) visit_value_at(std::size_t idx, Visitor &&visitor, Variants&&... vs) {
        return variant_visitor::visit_alternative_at(idx,
                                                     variant_visitor::make_value_visitor(std::forward<Visitor>(visitor)),
                                                     std::forward<Variants>(vs)...);
    }

    template <typename Visitor, typename... Variants>
    inline static constexpr decltype(auto) visit_value(Visitor &&visitor, Variants&&... vs) {
        return variant_visitor::visit_alternative(variant_visitor::make_value_visitor(std::forward<Visitor>(visitor)),
                                                  std::forward<Variants>(vs)...);
    }
};

template <deepfw::core::detail::variant_detail::alternative_member_availability DestructorAvailability, std::size_t I, typename... Ts> union storage;
template <deepfw::core::detail::variant_detail::alternative_member_availability DestructorAvailability, std::size_t I> union storage<DestructorAvailability, I> {};

#define DEEPFW_VARIANT_STORAGE_SPECIALIZATION(_m_DestructorAvailability, _m_DestructorBody) \
    template <std::size_t I, typename T, typename... Ts> \
    union storage<_m_DestructorAvailability, I, T, Ts...> \
    { \
    public: \
        explicit constexpr storage(deepfw::core::detail::variant_detail::valueless_tag) noexcept \
            : dummy_{} \
        { \
        } \
    \
        template <typename... Args> \
        explicit constexpr storage(std::integral_constant<std::size_t, 0>, Args&&... a) \
            : head_(deepfw::core::in_place, std::forward<Args>(a)...) \
        { \
        } \
    \
        template <std::size_t N, typename... Args> \
        explicit constexpr storage(std::integral_constant<std::size_t, N>, Args&&... a) \
            : tail_(std::integral_constant<std::size_t, N - 1>{}, std::forward<Args>(a)...) \
        { \
        } \
    \
        storage(storage &&) = default; \
        storage(const storage &) = default; \
    \
        _m_DestructorBody \
    \
        storage &operator=(storage &&) = default; \
        storage &operator=(const storage &) = default; \
    \
    private: \
        friend deepfw::core::detail::variant_detail::storage_acessor; \
    \
        char dummy_; \
        deepfw::core::detail::variant_detail::alternative_type<I, T> head_; \
        deepfw::core::detail::variant_detail::storage<_m_DestructorAvailability, I + 1, Ts...> tail_; \
    }

DEEPFW_VARIANT_STORAGE_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::trivially_available, ~storage() = default;);
DEEPFW_VARIANT_STORAGE_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::available, ~storage() {});
DEEPFW_VARIANT_STORAGE_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::unavailable, ~storage() = delete;);

#undef DEEPFW_VARIANT_STORAGE_SPECIALIZATION

template <typename AlternativeTraits> class base;

template <typename... Ts>
class base<deepfw::core::detail::variant_detail::alternative_traits<Ts...>>
{
public:
    using alternative_traits_type = deepfw::core::detail::variant_detail::alternative_traits<Ts...>;

    explicit constexpr base(deepfw::core::detail::variant_detail::valueless_tag t) noexcept
        : index_(alternative_traits_type::internal_variant_npos),
          data_(t)
    {
    }

    template <std::size_t I, typename... Args>
    explicit constexpr base(std::integral_constant<std::size_t, I> ic, Args&&... a)
        : index_(I),
          data_(ic, std::forward<Args>(a)...)
    {
    }

    constexpr bool is_valueless_by_exception() const noexcept {
        return this->index_ == alternative_traits_type::internal_variant_npos;
    }

    constexpr typename alternative_traits_type::internal_variant_index_type get_index() const noexcept {
        return this->index_;
    }

protected:
/*
* Havia um bug no GCC ao utilizar ref-qualifiers e o auto no tipo de retorno.
* Esse bug foi corrigido na versão 6.1.0
* Detalhes aqui: https://gcc.gnu.org/bugzilla/show_bug.cgi?id=60943
*/
#if defined(DEEP_COMPILER_GCC) && DEEP_COMPILER_VERSION < DEEP_COMPILER_MAKEVERSION(6, 1, 0)
#define DEEPFW_VARIANT_BASE_TYPE deepfw::core::detail::variant_detail::base<deepfw::core::detail::variant_detail::alternative_traits<Ts...>>

    inline constexpr DEEPFW_VARIANT_BASE_TYPE &as_base() & {
        return *this;
    }

    inline constexpr DEEPFW_VARIANT_BASE_TYPE &&as_base() && {
        return std::move(*this);
    }

    inline constexpr const DEEPFW_VARIANT_BASE_TYPE &as_base() const & {
        return *this;
    }

    inline constexpr const DEEPFW_VARIANT_BASE_TYPE &&as_base() const && {
        return std::move(*this);
    }

#undef DEEPFW_VARIANT_BASE_TYPE
#else
    inline constexpr auto &&as_base() & {
        return *this;
    }

    inline constexpr auto &&as_base() && {
        return std::move(*this);
    }

    inline constexpr auto &&as_base() const & {
        return *this;
    }

    inline constexpr auto &&as_base() const && {
        return std::move(*this);
    }
#endif

    static constexpr std::size_t get_alternative_count() {
        return sizeof...(Ts);
    }

    typename alternative_traits_type::internal_variant_index_type index_;

private:
    friend deepfw::core::detail::variant_detail::base_acessor;
    friend deepfw::core::detail::variant_detail::base_visitor;

    deepfw::core::detail::variant_detail::storage<alternative_traits_type::destructor_availability, 0, Ts...> data_;
};

template <typename AlternativeTraits, deepfw::core::detail::variant_detail::alternative_member_availability DestructorAvailability = AlternativeTraits::destructor_availability>
class destructor;

#define DEEPFW_VARIANT_DESTRUCTOR_SPECIALIZATION(_m_DestructorAvailability, _m_DestructorDefinition, _m_DestroyDefinition) \
    template <typename... Ts> \
    class destructor<deepfw::core::detail::variant_detail::alternative_traits<Ts...>, _m_DestructorAvailability> \
        : public deepfw::core::detail::variant_detail::base<deepfw::core::detail::variant_detail::alternative_traits<Ts...>> \
    { \
        using base_type = deepfw::core::detail::variant_detail::base<deepfw::core::detail::variant_detail::alternative_traits<Ts...>>; \
    \
    public: \
        using base_type::base_type; \
        using base_type::operator=; \
    \
        destructor(destructor &&) = default; \
        destructor(const destructor &) = default; \
    \
        _m_DestructorDefinition \
    \
        destructor& operator=(destructor &&) = default; \
        destructor& operator=(const destructor &) = default; \
    \
    protected: \
        _m_DestroyDefinition \
    }

DEEPFW_VARIANT_DESTRUCTOR_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::trivially_available,
                                         ~destructor() = default;,
                                         void destroy() noexcept { this->index_ = base_type::alternative_traits_type::internal_variant_npos; });

DEEPFW_VARIANT_DESTRUCTOR_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::available,
                                         ~destructor() { this->destroy(); },
                                         void destroy() noexcept {
                                             if(!this->is_valueless_by_exception()) {
                                                 deepfw::core::detail::variant_detail::base_visitor::visit_alternative([](auto &alt) noexcept {
                                                     using alt_type = std::decay_t<decltype(alt)>;
                                                     alt.~alt_type();
                                                 }, *this);
                                             }

                                             this->index_ = base_type::alternative_traits_type::internal_variant_npos;
                                         });

DEEPFW_VARIANT_DESTRUCTOR_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::unavailable,
                                         ~destructor() = delete;,
                                         void destroy() noexcept = delete;);

#undef DEEPFW_VARIANT_DESTRUCTOR_SPECIALIZATION

template <typename AlternativeTraits>
class constructor : public deepfw::core::detail::variant_detail::destructor<AlternativeTraits>
{
    using base_type = deepfw::core::detail::variant_detail::destructor<AlternativeTraits>;

public:
    using base_type::base_type;
    using base_type::operator=;

protected:
    template <std::size_t I, typename... Args>
    auto &do_construct_alternative(Args&&... a) {
        auto &val = constructor::do_construct_alternative_impl(
                        deepfw::core::detail::variant_detail::base_acessor::get_alternative<I>(*this),
                        std::forward<Args>(a)...
                    );

        this->index_ = I;

        return val;
    }

    template <typename T>
    void do_generic_construct(T &&other) {
        this->destroy();

        if(!other.is_valueless_by_exception()) {
            deepfw::core::detail::variant_detail::base_visitor::visit_alternative_at(
                other.get_index(),
                [](auto &this_alt, auto &&other_alt) {
                    constructor::do_construct_alternative_impl(this_alt, std::forward<decltype(other_alt)>(other_alt).value_);
                },
                *this,
                std::forward<T>(other)
            );

            this->index_ = other.get_index();
        }
    }

private:
    template <std::size_t I, typename T, typename... Args>
    static auto &do_construct_alternative_impl(deepfw::core::detail::variant_detail::alternative_type<I, T> &alt, Args&&... a) {
        ::new (reinterpret_cast<void *>(std::addressof(alt))) deepfw::core::detail::variant_detail::alternative_type<I, T>(deepfw::core::in_place, std::forward<Args>(a)...);
        return alt.value_;
    }
};

template <typename AlternativeTraits, deepfw::core::detail::variant_detail::alternative_member_availability MoveConstructorAvailability = AlternativeTraits::move_constructor_availability>
class move_constructor;

#define DEEPFW_VARIANT_MOVE_CONSTRUCTOR_SPECIALIZATION(_m_MoveConstructorAvailability, _m_MoveConstructorDefinition) \
    template <typename... Ts> \
    class move_constructor<deepfw::core::detail::variant_detail::alternative_traits<Ts...>, _m_MoveConstructorAvailability> \
        : public deepfw::core::detail::variant_detail::constructor<deepfw::core::detail::variant_detail::alternative_traits<Ts...>> \
    { \
        using base_type = deepfw::core::detail::variant_detail::constructor<deepfw::core::detail::variant_detail::alternative_traits<Ts...>>; \
    \
    public: \
        using base_type::base_type; \
        using base_type::operator=; \
    \
        _m_MoveConstructorDefinition \
        move_constructor(const move_constructor &) = default; \
        ~move_constructor() = default; \
    \
        move_constructor &operator=(move_constructor &&) = default; \
        move_constructor &operator=(const move_constructor &) = default; \
    }


DEEPFW_VARIANT_MOVE_CONSTRUCTOR_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::trivially_available,
                                               move_constructor(move_constructor &&) = default;);

DEEPFW_VARIANT_MOVE_CONSTRUCTOR_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::available,
                                               move_constructor(move_constructor &&other) noexcept(deepfw::core::conjunction<std::is_nothrow_move_constructible<Ts>...>::value)
                                                   : move_constructor(deepfw::core::detail::variant_detail::valueless_tag{})
                                               {
                                                   this->do_generic_construct(std::move(other));
                                               });

DEEPFW_VARIANT_MOVE_CONSTRUCTOR_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::unavailable,
                                               move_constructor(move_constructor &&) = delete;);

#undef DEEPFW_VARIANT_MOVE_CONSTRUCTOR_SPECIALIZATION

template <typename AlternativeTraits, deepfw::core::detail::variant_detail::alternative_member_availability CopyConstructorAvailability = AlternativeTraits::copy_constructor_availability>
class copy_constructor;

#define DEEPFW_VARIANT_COPY_CONSTRUCTOR_SPECIALIZATION(_m_CopyConstructorAvailability, _m_CopyConstructorDefinition) \
    template <typename... Ts> \
    class copy_constructor<deepfw::core::detail::variant_detail::alternative_traits<Ts...>, _m_CopyConstructorAvailability> \
        : public deepfw::core::detail::variant_detail::move_constructor<deepfw::core::detail::variant_detail::alternative_traits<Ts...>> \
    { \
        using base_type = deepfw::core::detail::variant_detail::move_constructor<deepfw::core::detail::variant_detail::alternative_traits<Ts...>>; \
    \
    public: \
        using base_type::base_type; \
        using base_type::operator=; \
    \
        copy_constructor(copy_constructor &&) = default; \
        _m_CopyConstructorDefinition \
        ~copy_constructor() = default; \
    \
        copy_constructor &operator=(copy_constructor &&) = default; \
        copy_constructor &operator=(const copy_constructor &) = default; \
    }

DEEPFW_VARIANT_COPY_CONSTRUCTOR_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::trivially_available,
                                               copy_constructor(const copy_constructor &) = default;);

DEEPFW_VARIANT_COPY_CONSTRUCTOR_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::available,
                                               copy_constructor(const copy_constructor &other) /* FIXME: noexcept? */
                                                   : copy_constructor(deepfw::core::detail::variant_detail::valueless_tag{})
                                               {
                                                   this->do_generic_construct(std::move(other));
                                               });

DEEPFW_VARIANT_COPY_CONSTRUCTOR_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::unavailable,
                                               copy_constructor(const copy_constructor &) = delete;);

#undef DEEPFW_VARIANT_COPY_CONSTRUCTOR_SPECIALIZATION

template <typename AlternativeTraits>
class assignment : public deepfw::core::detail::variant_detail::copy_constructor<AlternativeTraits>
{
    using base_type = deepfw::core::detail::variant_detail::copy_constructor<AlternativeTraits>;

public:
    using base_type::base_type;
    using base_type::operator=;

    template <std::size_t I, typename... Args>
    auto &do_emplace(Args&&... a) {
        this->destroy();
        return this->template do_construct_alternative<I>(std::forward<Args>(a)...);
    }

    template <std::size_t I, typename Arg>
    void do_assign_alternative(Arg &&a) {
        this->do_assign_alternative_impl(deepfw::core::detail::variant_detail::base_acessor::get_alternative<I>(*this),
                                         std::forward<Arg>(a));
    }

protected:
    template <typename T>
    void do_generic_assign(T &&other) {
        if(other.is_valueless_by_exception()) {
            if(!this->is_valueless_by_exception())
                this->destroy();
        } else {
            deepfw::core::detail::variant_detail::base_visitor::visit_alternative_at(
                other.get_index(),
                [this](auto &this_alt, auto &&other_alt) {
                    this->do_assign_alternative_impl(this_alt, std::forward<decltype(other_alt)>(other_alt).value_);
                },
                *this,
                std::forward<T>(other)
            );
        }
    }

private:
    template <std::size_t I, typename T, typename Arg>
    void do_assign_alternative_impl(deepfw::core::detail::variant_detail::alternative_type<I, T> &alt, Arg &&a) {
        if(this->get_index() == I) {
            alt.value_ = std::forward<Arg>(a);
        } else {
            using alt_value_type = typename deepfw::core::detail::variant_detail::alternative_type<I, T>::value_type;

            if(std::is_nothrow_constructible<alt_value_type, Arg>::value || !std::is_nothrow_move_constructible<alt_value_type>::value)
                this->do_emplace<I>(std::forward<Arg>(a));
            else
                this->do_emplace<I>(alt_value_type(std::forward<Arg>(a)));
        }
    }
};

template <typename AlternativeTraits, deepfw::core::detail::variant_detail::alternative_member_availability MoveAssignmentAvailability = AlternativeTraits::move_assignment_availability>
class move_assignment;

#define DEEPFW_VARIANT_MOVE_ASSIGNMENT_SPECIALIZATION(_m_MoveAssignmentAvailability, _m_MoveAssignmentDefinition) \
    template <typename... Ts> \
    class move_assignment<deepfw::core::detail::variant_detail::alternative_traits<Ts...>, _m_MoveAssignmentAvailability> \
        : public deepfw::core::detail::variant_detail::assignment<deepfw::core::detail::variant_detail::alternative_traits<Ts...>> \
    { \
        using base_type = deepfw::core::detail::variant_detail::assignment<deepfw::core::detail::variant_detail::alternative_traits<Ts...>>; \
    \
    public: \
        using base_type::base_type; \
        using base_type::operator=; \
    \
        move_assignment(move_assignment &&) = default; \
        move_assignment(const move_assignment &) = default; \
        ~move_assignment() = default; \
    \
        _m_MoveAssignmentDefinition \
        move_assignment &operator=(const move_assignment &) = default; \
    }

DEEPFW_VARIANT_MOVE_ASSIGNMENT_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::trivially_available,
                                              move_assignment &operator=(move_assignment &&) = default;);

DEEPFW_VARIANT_MOVE_ASSIGNMENT_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::available,
                                              move_assignment &operator=(move_assignment &&other)
                                                  noexcept(deepfw::core::conjunction<std::is_nothrow_move_constructible<Ts>..., std::is_nothrow_move_assignable<Ts>...>::value)
                                              {
                                                  this->do_generic_assign(std::move(other));
                                                  return *this;
                                              });

DEEPFW_VARIANT_MOVE_ASSIGNMENT_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::unavailable,
                                              move_assignment &operator=(move_assignment &&) = delete;);

#undef DEEPFW_VARIANT_MOVE_ASSIGNMENT_SPECIALIZATION

template <typename AlternativeTraits, deepfw::core::detail::variant_detail::alternative_member_availability CopyAssignmentAvailability = AlternativeTraits::copy_assignment_availability>
class copy_assignment;

#define DEEPFW_VARIANT_COPY_ASSIGNMENT_SPECIALIZATION(_m_CopyAssignmentAvailability, _m_CopyAssignmentDefinition) \
    template <typename... Ts> \
    class copy_assignment<deepfw::core::detail::variant_detail::alternative_traits<Ts...>, _m_CopyAssignmentAvailability> \
        : public deepfw::core::detail::variant_detail::move_assignment<deepfw::core::detail::variant_detail::alternative_traits<Ts...>> \
    { \
        using base_type = deepfw::core::detail::variant_detail::move_assignment<deepfw::core::detail::variant_detail::alternative_traits<Ts...>>; \
    \
    public: \
        using base_type::base_type; \
        using base_type::operator=; \
    \
        copy_assignment(copy_assignment &&) = default; \
        copy_assignment(const copy_assignment &) = default; \
        ~copy_assignment() = default; \
    \
        copy_assignment &operator=(copy_assignment &&) = default; \
        _m_CopyAssignmentDefinition \
    }

DEEPFW_VARIANT_COPY_ASSIGNMENT_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::trivially_available,
                                              copy_assignment &operator=(const copy_assignment &) = default;);

DEEPFW_VARIANT_COPY_ASSIGNMENT_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::available,
                                              copy_assignment &operator=(const copy_assignment &other) /* FIXME: noexcept? */ {
                                                  this->do_generic_assign(other);
                                                  return *this;
                                              });

DEEPFW_VARIANT_COPY_ASSIGNMENT_SPECIALIZATION(deepfw::core::detail::variant_detail::alternative_member_availability::unavailable,
                                              copy_assignment &operator=(const copy_assignment &) = delete;);

#undef DEEPFW_VARIANT_COPY_ASSIGNMENT_SPECIALIZATION

template <typename... Ts>
class implementation : public deepfw::core::detail::variant_detail::copy_assignment<deepfw::core::detail::variant_detail::alternative_traits<Ts...>>
{
    using base_type = deepfw::core::detail::variant_detail::copy_assignment<deepfw::core::detail::variant_detail::alternative_traits<Ts...>>;

public:
    using base_type::base_type;
    using base_type::operator=;

    void do_swap(implementation &other) {
        if(this->is_valueless_by_exception() && other.is_valueless_by_exception())
            return;

        if(this->get_index() == other.get_index()) {
            deepfw::core::detail::variant_detail::base_visitor::visit_alternative_at(
                other.get_index(),
                [](auto &this_alt, auto &other_alt) {
                    using std::swap;
                    swap(this_alt.value_, other_alt.value_);
                },
                *this,
                other
            );
        } else {
            implementation *a_ptr;
            implementation *b_ptr;

            if(!this->may_throw_on_move_construct() && other->may_throw_on_move_construct()) {
                a_ptr = std::addressof(other);
                b_ptr = this;
            } else {
                a_ptr = this;
                b_ptr = std::addressof(other);
            }

            implementation tmp(std::move(*b_ptr));

            try {
                b_ptr->do_generic_construct(std::move(*a_ptr));
            } catch(...) {
                if(!tmp.may_throw_on_move_construct())
                    b_ptr->do_generic_construct(std::move(tmp));

                throw;
            }

            a_ptr->do_generic_construct(std::move(tmp));
        }
    }

private:
    bool may_throw_on_move_construct() const {
        constexpr bool alt_nothrow[] = {std::is_nothrow_move_constructible<Ts>::value...};
        return !this->is_valueless_by_exception() && !alt_nothrow[this->get_index()];
    }
};

template <bool CanCopy, bool CanMove> struct sfinae_constructor_base {};

template <>
struct sfinae_constructor_base<false, false>
{
    sfinae_constructor_base() = default;
    sfinae_constructor_base(sfinae_constructor_base &&) = delete;
    sfinae_constructor_base(const sfinae_constructor_base &) = delete;

    sfinae_constructor_base& operator=(sfinae_constructor_base &&) = default;
    sfinae_constructor_base& operator=(const sfinae_constructor_base &) = default;
};

template <>
struct sfinae_constructor_base<true, false>
{
    sfinae_constructor_base() = default;
    sfinae_constructor_base(sfinae_constructor_base &&) = delete;
    sfinae_constructor_base(const sfinae_constructor_base &) = default;

    sfinae_constructor_base& operator=(sfinae_constructor_base &&) = default;
    sfinae_constructor_base& operator=(const sfinae_constructor_base &) = default;
};

template <>
struct sfinae_constructor_base<false, true>
{
    sfinae_constructor_base() = default;
    sfinae_constructor_base(sfinae_constructor_base &&) = default;
    sfinae_constructor_base(const sfinae_constructor_base &) = delete;

    sfinae_constructor_base& operator=(sfinae_constructor_base &&) = default;
    sfinae_constructor_base& operator=(const sfinae_constructor_base &) = default;
};

template <bool CanCopy, bool CanMove> struct sfinae_assignment_base {};

template <>
struct sfinae_assignment_base<false, false> {
    sfinae_assignment_base() = default;
    sfinae_assignment_base(sfinae_assignment_base &&) = default;
    sfinae_assignment_base(const sfinae_assignment_base &) = default;

    sfinae_assignment_base& operator=(sfinae_assignment_base &&) = delete;
    sfinae_assignment_base& operator=(const sfinae_assignment_base &) = delete;
};

template <>
struct sfinae_assignment_base<true, false> {
    sfinae_assignment_base() = default;
    sfinae_assignment_base(sfinae_assignment_base &&) = default;
    sfinae_assignment_base(const sfinae_assignment_base &) = default;

    sfinae_assignment_base& operator=(sfinae_assignment_base &&) = delete;
    sfinae_assignment_base& operator=(const sfinae_assignment_base &) = default;
};

template <>
struct sfinae_assignment_base<false, true> {
    sfinae_assignment_base() = default;
    sfinae_assignment_base(sfinae_assignment_base &&) = default;
    sfinae_assignment_base(const sfinae_assignment_base &) = default;

    sfinae_assignment_base& operator=(sfinae_assignment_base &&) = default;
    sfinae_assignment_base& operator=(const sfinae_assignment_base &) = delete;
};

} /* variant_detail */
} /* detail */

template <typename... Ts> class variant;

/* Variant size */
template <typename T> struct variant_size;
template <typename T> struct variant_size<const T> : deepfw::core::variant_size<T> {};
template <typename T> struct variant_size<volatile T> : deepfw::core::variant_size<T> {};
template <typename T> struct variant_size<const volatile T> : deepfw::core::variant_size<T> {};
template <typename... Ts> struct variant_size<deepfw::core::variant<Ts...>> : std::integral_constant<std::size_t, sizeof...(Ts)> {};

/* Variant alternative */
template <std::size_t I, typename T> struct variant_alternative;

template <std::size_t I, typename T>
using variant_alternative_t = typename deepfw::core::variant_alternative<I, T>::type;

template <std::size_t I, typename T> struct variant_alternative<I, const T> {
    using type = std::add_const_t<deepfw::core::variant_alternative_t<I, T>>;
};

template <std::size_t I, typename T> struct variant_alternative<I, volatile T> {
    using type = std::add_volatile_t<deepfw::core::variant_alternative_t<I, T>>;
};

template <std::size_t I, typename T> struct variant_alternative<I, const volatile T> {
    using type = std::add_cv_t<deepfw::core::variant_alternative_t<I, T>>;
};

template <std::size_t I, typename... Ts> struct variant_alternative<I, deepfw::core::variant<Ts...>> {
    static_assert(I < sizeof...(Ts), "Index out of bounds in deepfw::core::variant_alternative");
    using type = typename deepfw::core::detail::variant_detail::alternative_impl<I, 0, Ts...>::type;
};

/* monostate */
struct monostate {};

inline constexpr bool operator<(monostate, monostate) noexcept
{
    return false;
}

inline constexpr bool operator>(monostate, monostate) noexcept
{
    return false;
}

inline constexpr bool operator<=(monostate, monostate) noexcept
{
    return true;
}

inline constexpr bool operator>=(monostate, monostate) noexcept
{
    return true;
}

inline constexpr bool operator==(monostate, monostate) noexcept
{
    return true;
}

inline constexpr bool operator!=(monostate, monostate) noexcept
{
    return false;
}

/* variant */
template <typename... Ts> class variant
        : private deepfw::core::detail::variant_detail::sfinae_constructor_base<
                      deepfw::core::conjunction<std::is_copy_constructible<Ts>...>::value,
                      deepfw::core::conjunction<std::is_move_constructible<Ts>...>::value
                  >,
                  deepfw::core::detail::variant_detail::sfinae_assignment_base<
                      deepfw::core::conjunction<std::is_copy_constructible<Ts>..., std::is_copy_assignable<Ts>...>::value,
                      deepfw::core::conjunction<std::is_move_constructible<Ts>..., std::is_move_assignable<Ts>...>::value
                  >
{
    static_assert(sizeof...(Ts) >= 1, "variant must consist of at least one alternative.");
    static_assert(!deepfw::core::disjunction<std::is_void<Ts>...>::value, "variant can not have a void type as an alternative.");
    static_assert(!deepfw::core::disjunction<std::is_array<Ts>...>::value, "variant cannot have an array type as an alternative.");
    static_assert(!deepfw::core::disjunction<std::is_reference<Ts>...>::value, "variant cannot have a reference type as an alternative.");

    using first_type = deepfw::core::variant_alternative_t<0, variant>;

public:
    template <typename Dummy = void, typename = std::enable_if_t<deepfw::core::detail::delay_evaluation<std::is_default_constructible<first_type>, Dummy>::value>>
    constexpr variant() noexcept(std::is_nothrow_default_constructible<first_type>::value)
        : impl_(std::integral_constant<std::size_t, 0>{})
    {
    }

    variant(variant &&) = default;
    variant(const variant &) = default;
    ~variant() = default;

    template <typename Arg,
              typename = std::enable_if_t<!std::is_same<std::decay_t<Arg>, variant>::value>,
              /* FIXME: disable for in_place_type */
              /* FIXME: disable for in_place_index */
              typename BestMatch = typename deepfw::core::detail::variant_detail::best_alternative<Arg, Ts...>::type,
              std::size_t BestMatchIndex = deepfw::core::detail::variant_detail::find_unambiguous_alternative_index<BestMatch, Ts...>::value,
              typename = std::enable_if_t<std::is_constructible<BestMatch, Arg &&>::value>>
    constexpr variant(Arg &&a) noexcept(std::is_nothrow_constructible<BestMatch, Arg &&>::value)
        : impl_(std::integral_constant<std::size_t, BestMatchIndex>{}, std::forward<Arg>(a))
    {
    }

    /* FIXME: create in_place_index constructor */
    /* FIXME: create in_place_type constructor */

    template <typename Dummy = void,
              typename = std::enable_if_t<
                             deepfw::core::conjunction<
                                 deepfw::core::detail::delay_evaluation<std::is_move_constructible<Ts>, Dummy>...
                                 /* FIXME: implement is_swappable: deepfw::core::detail::delay_evaluation<std::is_swappable<Ts>, Dummy>... */
                             >::value
                         >
              >
    void swap(variant &other) noexcept(deepfw::core::conjunction<std::is_nothrow_move_constructible<Ts>... /* FIXME: std::is_nothrow_swappable<Ts>... */>::value) {
        this->impl_.do_swap(other.impl_);
    }

    constexpr bool valueless_by_exception() const noexcept {
        return this->impl_.is_valueless_by_exception();
    }

    constexpr std::size_t index() const noexcept {
        return this->valueless_by_exception() ? deepfw::core::variant_npos : this->impl_.get_index();
    }

    variant &operator=(variant &&) = default;
    variant &operator=(const variant &) = default;

    template <typename Arg,
              typename = std::enable_if_t<!std::is_same<std::decay_t<Arg>, variant>::value>,
              typename BestMatch = typename deepfw::core::detail::variant_detail::best_alternative<Arg, Ts...>::type,
              std::size_t BestMatchIndex = deepfw::core::detail::variant_detail::find_unambiguous_alternative_index<BestMatch, Ts...>::value,
              typename = std::enable_if_t<std::is_assignable<BestMatch &, Arg &&>::value && std::is_constructible<BestMatch, Arg &&>::value>>
    variant &operator=(Arg &&a) noexcept(std::is_nothrow_assignable<BestMatch &, Arg &&>::value && std::is_nothrow_constructible<BestMatch, Arg &&>::value)
    {
        this->impl_.template do_assign_alternative<BestMatchIndex>(std::forward<Arg>(a));
        return *this;
    }

private:
    friend deepfw::core::detail::variant_detail::variant_visitor;

    deepfw::core::detail::variant_detail::implementation<Ts...> impl_;
};

template <typename Visitor, typename... Variants>
inline constexpr decltype(auto) visit(Visitor &&visitor, Variants&&... vs)
{
    const bool valueless_array[] = { vs.valueless_by_exception()... };

    for(bool is_valueless : valueless_array) {
        if(is_valueless) {
            /* FIXME: throw bad_variant_access */
        }
    }

    return deepfw::core::detail::variant_detail::variant_visitor::visit_value(std::forward<Visitor>(visitor),
                                                                              std::forward<Variants>(vs)...);
}

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

namespace std {

/* FIXME: implement hash<deepfw::core::variant<...>> */

template <> struct hash<deepfw::core::monostate>
{
    using result_type = std::size_t;
    using argument_type = deepfw::core::monostate;

    inline result_type operator()(const argument_type &) const noexcept {
        return 55257222;
    }
};

template <typename... Ts>
inline auto swap(deepfw::core::variant<Ts...> &a, deepfw::core::variant<Ts...> &b) noexcept(noexcept(a.swap(b))) -> decltype(a.swap(b))
{
    return a.swap(b);
}

} /* std */

#endif /* __DEEPFW_CORE_VARIANT_HPP_INCLUDED */
