#ifndef DEEP_CORE_ANY_HPP_INCLUDED
#define DEEP_CORE_ANY_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/utility.hpp"

#include <new>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace any_impl {

template <typename T>
struct is_in_place_type_impl : std::false_type {};

template <typename T>
struct is_in_place_type_impl<deep::core::in_place_type_t<T>> : std::true_type {};

template <typename T>
struct is_in_place_type : deep::core::detail::any_impl::is_in_place_type_impl<std::remove_cv_t<T>> {};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE type_information
{
public:
    static std::uintptr_t get_unique_id() noexcept;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE type_information<const T> : public deep::core::detail::any_impl::type_information<T> {};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE type_information<volatile T> : public deep::core::detail::any_impl::type_information<T> {};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE type_information<const volatile T> : public deep::core::detail::any_impl::type_information<T> {};

#define DEEPBASE_CORE_ANY_DECLARE_TYPE_INFORMATION(_m_Visibility, _m_Type) \
    namespace deep { \
    namespace core { \
    DEEPBASE_VERSIONNAMESPACE_BEGIN \
    namespace detail { \
    namespace any_impl { \
    \
    template <> \
    class _m_Visibility type_information<_m_Type> \
    { \
    public: \
        static std::uintptr_t get_unique_id() noexcept; \
    }; \
    \
    } \
    } \
    DEEPBASE_VERSIONNAMESPACE_END \
    } \
    }

#define DEEPBASE_CORE_ANY_DEFINE_TYPE_INFORMATION(_m_Type) \
    std::uintptr_t deep::core::detail::any_impl::type_information<_m_Type>::get_unique_id() noexcept \
    { \
        static unsigned char s_dummy = 0; \
        return reinterpret_cast<std::uintptr_t>(&s_dummy); \
    }

class storage_handler_parameter;

using storage_handler_entry_point_t = void (*)(deep::core::detail::any_impl::storage_handler_parameter &&);

struct DEEPBASE_CORE_VISIBILITY_HIDDEN storage
{
    static constexpr std::size_t buffer_size      = sizeof(void *) * 2;
    static constexpr std::size_t buffer_alignment = alignof(void *);

    constexpr storage() noexcept : handler_{nullptr}, ptr_{nullptr}
    {
    }

    storage(storage &&) = delete;
    storage(const storage &) = delete;
    ~storage() noexcept = default;

    storage &operator=(storage &&) = delete;
    storage &operator=(const storage &) = delete;

    deep::core::detail::any_impl::storage_handler_entry_point_t handler_;
    union {
        void *ptr_;
        alignas(storage::buffer_alignment) unsigned char buffer_[storage::buffer_size];
    };
};

enum class storage_handler_action {
    move_construct,
    copy_construct,
    destroy,
    get_type_id,
    get_data_pointer,
    get_const_data_pointer
};

class DEEPBASE_CORE_VISIBILITY_HIDDEN storage_handler_parameter
{
public:
    struct move_construct;
    struct copy_construct;
    struct destroy;
    struct get_type_id;
    struct get_data_pointer;
    struct get_const_data_pointer;

    constexpr deep::core::detail::any_impl::storage_handler_action get_action() const noexcept {
        return this->action_;
    }

protected:
    constexpr explicit storage_handler_parameter(deep::core::detail::any_impl::storage_handler_action a) noexcept
        : action_{a}
    {
    }

private:
    deep::core::detail::any_impl::storage_handler_action action_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN storage_handler_parameter::move_construct : deep::core::detail::any_impl::storage_handler_parameter
{
    constexpr explicit move_construct(deep::core::detail::any_impl::storage &target, deep::core::detail::any_impl::storage &source) noexcept
        : deep::core::detail::any_impl::storage_handler_parameter(deep::core::detail::any_impl::storage_handler_action::move_construct),
          target_(&target),
          source_(&source)
    {
    }

    deep::core::detail::any_impl::storage *target_;
    deep::core::detail::any_impl::storage *source_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN storage_handler_parameter::copy_construct : deep::core::detail::any_impl::storage_handler_parameter
{
    constexpr explicit copy_construct(deep::core::detail::any_impl::storage &target, const deep::core::detail::any_impl::storage &source) noexcept
        : deep::core::detail::any_impl::storage_handler_parameter(deep::core::detail::any_impl::storage_handler_action::copy_construct),
          target_(&target),
          source_(&source)
    {
    }

    deep::core::detail::any_impl::storage *target_;
    const deep::core::detail::any_impl::storage *source_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN storage_handler_parameter::destroy : deep::core::detail::any_impl::storage_handler_parameter
{
    constexpr explicit destroy(deep::core::detail::any_impl::storage &s) noexcept
        : deep::core::detail::any_impl::storage_handler_parameter(deep::core::detail::any_impl::storage_handler_action::destroy),
          storage_(&s)
    {
    }

    deep::core::detail::any_impl::storage *storage_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN storage_handler_parameter::get_type_id : deep::core::detail::any_impl::storage_handler_parameter
{
    constexpr explicit get_type_id(std::uintptr_t &id) noexcept
        : deep::core::detail::any_impl::storage_handler_parameter(deep::core::detail::any_impl::storage_handler_action::get_type_id),
          id_(&id)
    {
    }

    std::uintptr_t *id_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN storage_handler_parameter::get_data_pointer : deep::core::detail::any_impl::storage_handler_parameter
{
    constexpr explicit get_data_pointer(deep::core::detail::any_impl::storage &s, void *&ptr, std::uintptr_t required_id = 0) noexcept
        : deep::core::detail::any_impl::storage_handler_parameter(deep::core::detail::any_impl::storage_handler_action::get_data_pointer),
          pointer_(&ptr),
          required_id_(required_id),
          storage_(&s)
    {
    }

    void **pointer_;
    std::uintptr_t required_id_;
    deep::core::detail::any_impl::storage *storage_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN storage_handler_parameter::get_const_data_pointer : deep::core::detail::any_impl::storage_handler_parameter
{
    constexpr explicit get_const_data_pointer(const deep::core::detail::any_impl::storage &s, const void *&ptr, std::uintptr_t required_id = 0) noexcept
        : deep::core::detail::any_impl::storage_handler_parameter(deep::core::detail::any_impl::storage_handler_action::get_const_data_pointer),
          pointer_(&ptr),
          required_id_(required_id),
          storage_(&s)
    {
    }

    const void **pointer_;
    std::uintptr_t required_id_;
    const deep::core::detail::any_impl::storage *storage_;
};

template <typename T, bool MustAllocateDynamically>
class storage_handler_base;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage_handler_base<T, false>
{
protected:
    template <typename... Args>
    static T *allocate(deep::core::detail::any_impl::storage &s, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
        return new (static_cast<void *>(s.buffer_)) T(std::forward<Args>(a)...);
    }

    static void move_construct_impl(deep::core::detail::any_impl::storage &target, deep::core::detail::any_impl::storage &source) noexcept {
        static_assert(std::is_nothrow_move_constructible<T>::value, "Esta especialização não deveria estar sendo utilizada para esta tipo");

        new (static_cast<void *>(target.buffer_)) T(std::move(*storage_handler_base::get_memory_block(source)));

        target.handler_ = source.handler_;

        storage_handler_base::destroy_impl(source);

        source.handler_ = nullptr;
    }

    static void destroy_impl(deep::core::detail::any_impl::storage &s) noexcept(std::is_nothrow_destructible<T>::value) {
        storage_handler_base::get_memory_block(s)->~T();
    }

    static T *get_memory_block(deep::core::detail::any_impl::storage &s) noexcept {
        return static_cast<T *>(static_cast<void *>(s.buffer_));
    }

    static const T *get_memory_block(const deep::core::detail::any_impl::storage &s) noexcept {
        return static_cast<const T *>(static_cast<const void *>(s.buffer_));
    }
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage_handler_base<T, true>
{
protected:
    template <typename... Args>
    static T *allocate(deep::core::detail::any_impl::storage &s, Args &&... a) {
        T *ptr = new T(std::forward<Args>(a)...);

        s.ptr_ = ptr;

        return ptr;
    }

    static void move_construct_impl(deep::core::detail::any_impl::storage &target, deep::core::detail::any_impl::storage &source) noexcept {
        target.ptr_ = source.ptr_;
        target.handler_ = source.handler_;

        source.ptr_ = nullptr;
        source.handler_ = nullptr;
    }

    static void destroy_impl(deep::core::detail::any_impl::storage &s) {
        delete storage_handler_base::get_memory_block(s);
    }

    static T *get_memory_block(deep::core::detail::any_impl::storage &s) noexcept {
        return static_cast<T *>(s.ptr_);
    }

    static const T *get_memory_block(const deep::core::detail::any_impl::storage &s) noexcept {
        return static_cast<const T *>(s.ptr_);
    }
};

template <typename T>
using storage_handler_base_t = deep::core::detail::any_impl::storage_handler_base<
                               T,
                               std::is_nothrow_move_constructible<T>::value && (sizeof(T) > deep::core::detail::any_impl::storage::buffer_size ||
                                                                               alignof(T) > deep::core::detail::any_impl::storage::buffer_alignment)
                           >;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE storage_handler : public deep::core::detail::any_impl::storage_handler_base_t<T>
{
public:
    template <typename... Args>
    static T *create(deep::core::detail::any_impl::storage &s, Args &&... a) {
        T *ptr = storage_handler::allocate(s, std::forward<Args>(a)...);

        s.handler_ = &storage_handler::handle;

        return ptr;
    }

private:
    static void destroy(deep::core::detail::any_impl::storage *s) {
        storage_handler::destroy_impl(*s);
        s->handler_ = nullptr;
    }

    static void destroy(deep::core::detail::any_impl::storage_handler_parameter::destroy &&args) {
        storage_handler::destroy(args.storage_);
    }

    static void move_construct(deep::core::detail::any_impl::storage_handler_parameter::move_construct &&args) noexcept {
        storage_handler::move_construct_impl(*args.target_, *args.source_);
    }

    static void copy_construct(deep::core::detail::any_impl::storage_handler_parameter::copy_construct &&args) {
        storage_handler::create(*args.target_, *storage_handler::get_memory_block(*args.source_));
    }

    static void get_type_id(deep::core::detail::any_impl::storage_handler_parameter::get_type_id &&args) {
        *args.id_ = deep::core::detail::any_impl::type_information<T>::get_unique_id();
    }

    static void get_data_pointer(deep::core::detail::any_impl::storage_handler_parameter::get_data_pointer &&args) {
        if(args.required_id_ != 0 && args.required_id_ != deep::core::detail::any_impl::type_information<T>::get_unique_id())
            *args.pointer_ = nullptr;
        else
            *args.pointer_ = storage_handler::get_memory_block(*args.storage_);
    }

    static void get_data_pointer(deep::core::detail::any_impl::storage_handler_parameter::get_const_data_pointer &&args) {
        if(args.required_id_ != 0 && args.required_id_ != deep::core::detail::any_impl::type_information<T>::get_unique_id())
            *args.pointer_ = nullptr;
        else
            *args.pointer_ = storage_handler::get_memory_block(*args.storage_);
    }

    static void handle(deep::core::detail::any_impl::storage_handler_parameter &&param) {
        switch(param.get_action()) {
        case deep::core::detail::any_impl::storage_handler_action::move_construct:
            storage_handler::move_construct(static_cast<deep::core::detail::any_impl::storage_handler_parameter::move_construct &&>(param));
            break;

        case deep::core::detail::any_impl::storage_handler_action::copy_construct:
            storage_handler::copy_construct(static_cast<deep::core::detail::any_impl::storage_handler_parameter::copy_construct &&>(param));
            break;

        case deep::core::detail::any_impl::storage_handler_action::destroy:
            storage_handler::destroy(static_cast<deep::core::detail::any_impl::storage_handler_parameter::destroy &&>(param));
            break;

        case deep::core::detail::any_impl::storage_handler_action::get_type_id:
            storage_handler::get_type_id(static_cast<deep::core::detail::any_impl::storage_handler_parameter::get_type_id &&>(param));
            break;

        case deep::core::detail::any_impl::storage_handler_action::get_data_pointer:
            storage_handler::get_data_pointer(static_cast<deep::core::detail::any_impl::storage_handler_parameter::get_data_pointer &&>(param));
            break;

        case deep::core::detail::any_impl::storage_handler_action::get_const_data_pointer:
            storage_handler::get_data_pointer(static_cast<deep::core::detail::any_impl::storage_handler_parameter::get_const_data_pointer &&>(param));
            break;
        }
    }
};

template <typename T>
using storage_handler_t = deep::core::detail::any_impl::storage_handler<T>;

} /* any_impl */
} /* detail */

class any;

template <typename T>
T *any_cast(deep::core::any *) noexcept;

template <typename T>
const T *any_cast(const deep::core::any *) noexcept;

class DEEPBASE_CORE_VISIBILITY_HIDDEN any
{
public:
    constexpr any() noexcept = default;

    any(any &&other) noexcept : any()
    {
        if(other.has_value())
            other.storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::move_construct(this->storage_, other.storage_));
    }

    any(const any &other) : any()
    {
        if(other.has_value())
            other.storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::copy_construct(this->storage_, other.storage_));
    }

    ~any() {
        this->reset();
    }

    template <
        typename T,
        typename VT = std::decay_t<T>,
        std::enable_if_t<
            !std::is_same<VT, any>::value && !deep::core::detail::any_impl::is_in_place_type<VT>::value && std::is_copy_constructible<VT>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit any(T &&value)
    {
        deep::core::detail::any_impl::storage_handler_t<VT>::create(this->storage_, std::forward<T>(value));
    }

    template <
        typename T,
        typename... Args,
        typename VT = std::decay_t<T>,
        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit any(deep::core::in_place_type_t<T>, Args &&... a)
        : any()
    {
        this->emplace<T>(std::forward<Args>(a)...);
    }

    template <
        typename T,
        typename U,
        typename... Args,
        typename VT = std::decay_t<T>,
        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, std::initializer_list<U> &, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit any(deep::core::in_place_type_t<T>, std::initializer_list<U> ilist, Args &&... a)
        : any()
    {
        this->emplace<T>(ilist, std::forward<Args>(a)...);
    }

    template <typename T, typename... Args, typename VT = std::decay_t<T>>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                std::is_copy_constructible<VT>::value && std::is_constructible<VT, Args...>::value,
                                                VT &
                                            > emplace(Args &&... a)
    {
        this->reset();
        return *deep::core::detail::any_impl::storage_handler_t<VT>::create(this->storage_, std::forward<Args>(a)...);
    }

    template <typename T, typename U, typename... Args, typename VT = std::decay_t<T>>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                std::is_copy_constructible<VT>::value && std::is_constructible<VT, Args...>::value,
                                                VT &
                                            > emplace(std::initializer_list<U> il, Args &&... a)
    {
        this->reset();
        return *deep::core::detail::any_impl::storage_handler_t<VT>::create(this->storage_, il, std::forward<Args>(a)...);
    }

    void reset() noexcept
    {
        if(this->has_value())
            this->storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::destroy(this->storage_));
    }

    void swap(any &other) noexcept
    {
        if(this == &other)
            return;

        if(this->has_value() && other.has_value()) {
            deep::core::detail::any_impl::storage tmp;

            this->storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::move_construct(tmp, this->storage_));
            other.storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::move_construct(this->storage_, other.storage_));
            tmp.handler_(deep::core::detail::any_impl::storage_handler_parameter::move_construct(other.storage_, tmp));
        } else if(this->has_value()) {
            this->storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::move_construct(other.storage_, this->storage_));
        } else if(other.has_value()) {
            other.storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::move_construct(this->storage_, other.storage_));
        }
    }

    /*
    * TODO: Criar macro para ser possível utilizar o constexpr aqui no GCC < 7.2 (e nos outros
    *       compiladores que suportam). Para mais informações ver:
    *
    *           + https://gcc.gnu.org/bugzilla/show_bug.cgi?id=66297
    *           + http://www.open-std.org/jtc1/sc22/wg21/docs/cwg_defects.html#1684
    *           + https://clang.llvm.org/cxx_dr_status.html
    */
    /*constexpr*/ bool has_value() const noexcept {
        return this->storage_.handler_ != nullptr;
    }

    //const type_info& type() const noexcept;
    //std::uintptr_t get_type_unique_id() const {
    //    if(!this->has_value())
    //        return 0;
    //
    //    std::uintptr_t id;
    //
    //    this->storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::get_type_id(id));
    //
    //    return id;
    //}

    any &operator=(any &&other) noexcept {
        deep::core::any(std::move(other)).swap(*this);
        return *this;
    }

    any &operator=(const any &other) {
        deep::core::any(other).swap(*this);
        return *this;
    }

    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                !std::is_same<std::decay_t<T>, any>::value && std::is_copy_constructible<std::decay_t<T>>::value,
                                                any &
                                            > operator=(T &&value)
    {
        deep::core::any tmp(deep::core::in_place_type_t<std::decay_t<T>>{}, std::forward<T>(value));

        tmp.swap(*this);

        return *this;
    }

private:
    template <typename T>
    friend T *deep::core::any_cast(deep::core::any *) noexcept;

    template <typename T>
    friend const T *deep::core::any_cast(const deep::core::any *) noexcept;

    deep::core::detail::any_impl::storage storage_;
};

template <typename T, typename... Args>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE deep::core::any make_any(Args &&... a)
{
    return deep::core::any(deep::core::in_place_type_t<T>{}, std::forward<Args>(a)...);
}

template <typename T, typename U, typename... Args>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE deep::core::any make_any(std::initializer_list<U> il, Args &&... a)
{
    return deep::core::any(deep::core::in_place_type_t<T>{}, il, std::forward<Args>(a)...);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE T *any_cast(deep::core::any *operand) noexcept
{
    if(operand == nullptr || !operand->has_value())
        return nullptr;

    void *ptr = nullptr;

    operand->storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::get_data_pointer(operand->storage_,
                                                                                                         ptr,
                                                                                                         deep::core::detail::any_impl::type_information<T>::get_unique_id()));

    return static_cast<T *>(ptr);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE const T *any_cast(const deep::core::any *operand) noexcept
{
    if(operand == nullptr || !operand->has_value())
        return nullptr;

    const void *ptr = nullptr;

    operand->storage_.handler_(deep::core::detail::any_impl::storage_handler_parameter::get_const_data_pointer(operand->storage_,
                                                                                                               ptr,
                                                                                                               deep::core::detail::any_impl::type_information<T>::get_unique_id()));

    return static_cast<const T *>(ptr);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace std {

inline void swap(deep::core::any &a, deep::core::any &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_CORE_ANY_HPP_INCLUDED */
