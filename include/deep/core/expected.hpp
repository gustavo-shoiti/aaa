#ifndef DEEPBASE_CORE_EXPECTED_HPP_INCLUDED
#define DEEPBASE_CORE_EXPECTED_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/show_message_and_exit.hpp"
#include "deep/core/variant.hpp"

#include <algorithm>
#include <new>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <typename T> class expected;
template <typename T> class unexpected;

namespace detail {
namespace expected_impl {

template <typename T>
struct is_expected_impl : std::false_type {};

template <typename T>
struct is_expected_impl<deep::core::expected<T>> : std::true_type {};

template <typename T>
struct is_unexpected_impl : std::false_type {};

template <typename T>
struct is_unexpected_impl<deep::core::unexpected<T>> : std::true_type {};

template <typename T>
struct is_expected : deep::core::detail::expected_impl::is_expected_impl<std::remove_cv_t<T>> {};

template <typename T>
struct is_unexpected : deep::core::detail::expected_impl::is_unexpected_impl<std::remove_cv_t<T>> {};

template <typename T>
struct is_in_place_type_impl : std::false_type {};

template <typename T>
struct is_in_place_type_impl<deep::core::in_place_type_t<T>> : std::true_type {};

template <typename T>
struct is_in_place_type : deep::core::detail::expected_impl::is_in_place_type_impl<std::remove_cv_t<T>> {};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_type_information
{
public:
    static std::size_t dump_error_info(const T &error, char *buffer, std::size_t buffer_size);
    static std::uintptr_t get_unique_id() noexcept;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_type_information<const T> : public deep::core::detail::expected_impl::error_type_information<T> {};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_type_information<volatile T> : public deep::core::detail::expected_impl::error_type_information<T> {};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE error_type_information<const volatile T> : public deep::core::detail::expected_impl::error_type_information<T> {};

#define DEEPBASE_CORE_EXPECTED_DECLARE_ERROR_TYPE_INFORMATION(_m_Visibility, _m_Type) \
    namespace deep { \
    namespace core { \
    DEEPBASE_VERSIONNAMESPACE_BEGIN \
    namespace detail { \
    namespace expected_impl { \
    \
    template <> \
    class _m_Visibility error_type_information<_m_Type> \
    { \
    public: \
        static std::size_t dump_error_info(const _m_Type &error, char *buffer, std::size_t buffer_size); \
        static std::uintptr_t get_unique_id() noexcept; \
    }; \
    \
    } \
    } \
    DEEPBASE_VERSIONNAMESPACE_END \
    } \
    }

#define DEEPBASE_CORE_EXPECTED_DEFINE_ERROR_TYPE_INFORMATION(_m_Type, _m_DumpErrorFunction) \
    std::size_t deep::core::detail::expected_impl::error_type_information<_m_Type>::dump_error_info(const _m_Type &error, char *buffer, std::size_t buffer_size) \
    { \
        return _m_DumpErrorFunction(error, buffer, buffer_size); \
    } \
    \
    std::uintptr_t deep::core::detail::expected_impl::error_type_information<_m_Type>::get_unique_id() noexcept \
    { \
        static unsigned char s_dummy = 0; \
        return reinterpret_cast<std::uintptr_t>(&s_dummy); \
    }

class any_storage_handler_parameter;

using any_storage_handler_entry_point_t = void (*)(deep::core::detail::expected_impl::any_storage_handler_parameter &&);

struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage
{
    static constexpr std::size_t buffer_size      = sizeof(void *) * 2;
    static constexpr std::size_t buffer_alignment = alignof(void *);

    constexpr any_storage() noexcept : handler_{nullptr}, ptr_{nullptr}
    {
    }

    any_storage(any_storage &&) = delete;
    any_storage(const any_storage &) = delete;
    ~any_storage() noexcept = default;

    any_storage &operator=(any_storage &&) = delete;
    any_storage &operator=(const any_storage &) = delete;

    deep::core::detail::expected_impl::any_storage_handler_entry_point_t handler_;
    union {
        void *ptr_;
        alignas(any_storage::buffer_alignment) unsigned char buffer_[any_storage::buffer_size];
    };
};

enum class any_storage_handler_action {
    move_construct,
    copy_construct,
    destroy,
    get_type_id,
    get_data_pointer,
    get_const_data_pointer,
    dump
};

class DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter
{
public:
    struct move_construct;
    struct copy_construct;
    struct destroy;
    struct get_type_id;
    struct get_data_pointer;
    struct get_const_data_pointer;
    struct dump;

    constexpr deep::core::detail::expected_impl::any_storage_handler_action get_action() const noexcept {
        return this->action_;
    }

protected:
    constexpr explicit any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action a) noexcept
        : action_{a}
    {
    }

private:
    deep::core::detail::expected_impl::any_storage_handler_action action_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::move_construct : deep::core::detail::expected_impl::any_storage_handler_parameter
{
    constexpr explicit move_construct(deep::core::detail::expected_impl::any_storage &target, deep::core::detail::expected_impl::any_storage &source) noexcept
        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::move_construct),
          target_(&target),
          source_(&source)
    {
    }

    deep::core::detail::expected_impl::any_storage *target_;
    deep::core::detail::expected_impl::any_storage *source_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::copy_construct : deep::core::detail::expected_impl::any_storage_handler_parameter
{
    constexpr explicit copy_construct(deep::core::detail::expected_impl::any_storage &target, const deep::core::detail::expected_impl::any_storage &source) noexcept
        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::copy_construct),
          target_(&target),
          source_(&source)
    {
    }

    deep::core::detail::expected_impl::any_storage *target_;
    const deep::core::detail::expected_impl::any_storage *source_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::destroy : deep::core::detail::expected_impl::any_storage_handler_parameter
{
    constexpr explicit destroy(deep::core::detail::expected_impl::any_storage &s) noexcept
        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::destroy),
          storage_(&s)
    {
    }

    deep::core::detail::expected_impl::any_storage *storage_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::get_type_id : deep::core::detail::expected_impl::any_storage_handler_parameter
{
    constexpr explicit get_type_id(std::uintptr_t &id) noexcept
        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::get_type_id),
          id_(&id)
    {
    }

    std::uintptr_t *id_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::get_data_pointer : deep::core::detail::expected_impl::any_storage_handler_parameter
{
    constexpr explicit get_data_pointer(deep::core::detail::expected_impl::any_storage &s, void *&ptr) noexcept
        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::get_data_pointer),
          pointer_(&ptr),
          storage_(&s)
    {
    }

    void **pointer_;
    deep::core::detail::expected_impl::any_storage *storage_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::get_const_data_pointer : deep::core::detail::expected_impl::any_storage_handler_parameter
{
    constexpr explicit get_const_data_pointer(const deep::core::detail::expected_impl::any_storage &s, const void *&ptr) noexcept
        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::get_const_data_pointer),
          pointer_(&ptr),
          storage_(&s)
    {
    }

    const void **pointer_;
    const deep::core::detail::expected_impl::any_storage *storage_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN any_storage_handler_parameter::dump : deep::core::detail::expected_impl::any_storage_handler_parameter
{
    constexpr explicit dump(const deep::core::detail::expected_impl::any_storage &s, char *buffer, std::size_t buffer_size, std::size_t &total_bytes) noexcept
        : deep::core::detail::expected_impl::any_storage_handler_parameter(deep::core::detail::expected_impl::any_storage_handler_action::dump),
          buffer_(buffer),
          buffer_size_(buffer_size),
          total_bytes_(&total_bytes),
          storage_(&s)
    {
    }

    char *buffer_;
    std::size_t buffer_size_;
    std::size_t *total_bytes_;
    const deep::core::detail::expected_impl::any_storage *storage_;
};

template <typename T, bool MustAllocateDynamically>
class any_storage_handler_base;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE any_storage_handler_base<T, false>
{
protected:
    template <typename... Args>
    static T *allocate(deep::core::detail::expected_impl::any_storage &s, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args &&...>::value) {
        return new (static_cast<void *>(s.buffer_)) T(std::forward<Args>(a)...);
    }

    static void move_construct_impl(deep::core::detail::expected_impl::any_storage &target, deep::core::detail::expected_impl::any_storage &source) noexcept {
        static_assert(std::is_nothrow_move_constructible<T>::value, "Esta especialização não deveria estar sendo utilizada para esta tipo");

        new (static_cast<void *>(target.buffer_)) T(std::move(*any_storage_handler_base::get_memory_block(source)));

        target.handler_ = source.handler_;

        any_storage_handler_base::destroy_impl(source);

        source.handler_ = nullptr;
    }

    static void destroy_impl(deep::core::detail::expected_impl::any_storage &s) noexcept(std::is_nothrow_destructible<T>::value) {
        any_storage_handler_base::get_memory_block(s)->~T();
    }

    static T *get_memory_block(deep::core::detail::expected_impl::any_storage &s) noexcept {
        return static_cast<T *>(static_cast<void *>(s.buffer_));
    }

    static const T *get_memory_block(const deep::core::detail::expected_impl::any_storage &s) noexcept {
        return static_cast<const T *>(static_cast<const void *>(s.buffer_));
    }
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE any_storage_handler_base<T, true>
{
protected:
    template <typename... Args>
    static T *allocate(deep::core::detail::expected_impl::any_storage &s, Args &&... a) {
        T *ptr = new T(std::forward<Args>(a)...);

        s.ptr_ = ptr;

        return ptr;
    }

    static void move_construct_impl(deep::core::detail::expected_impl::any_storage &target, deep::core::detail::expected_impl::any_storage &source) noexcept {
        target.ptr_ = source.ptr_;
        target.handler_ = source.handler_;

        source.ptr_ = nullptr;
        source.handler_ = nullptr;
    }

    static void destroy_impl(deep::core::detail::expected_impl::any_storage &s) {
        delete any_storage_handler_base::get_memory_block(s);
    }

    static T *get_memory_block(deep::core::detail::expected_impl::any_storage &s) noexcept {
        return static_cast<T *>(s.ptr_);
    }

    static const T *get_memory_block(const deep::core::detail::expected_impl::any_storage &s) noexcept {
        return static_cast<const T *>(s.ptr_);
    }
};

template <typename T>
using any_storage_handler_base_t = deep::core::detail::expected_impl::any_storage_handler_base<
                                   T,
                                   std::is_nothrow_move_constructible<T>::value && (sizeof(T) > deep::core::detail::expected_impl::any_storage::buffer_size ||
                                                                                   alignof(T) > deep::core::detail::expected_impl::any_storage::buffer_alignment)
                               >;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE any_storage_handler : public deep::core::detail::expected_impl::any_storage_handler_base_t<T>
{
public:
    template <typename... Args>
    static T *create(deep::core::detail::expected_impl::any_storage &s, Args &&... a) {
        T *ptr = any_storage_handler::allocate(s, std::forward<Args>(a)...);

        s.handler_ = &any_storage_handler::handle;

        return ptr;
    }

private:
    static void destroy(deep::core::detail::expected_impl::any_storage *s) {
        any_storage_handler::destroy_impl(*s);
        s->handler_ = nullptr;
    }

    static void destroy(deep::core::detail::expected_impl::any_storage_handler_parameter::destroy &&args) {
        any_storage_handler::destroy(args.storage_);
    }

    static void move_construct(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct &&args) noexcept {
        any_storage_handler::move_construct_impl(*args.target_, *args.source_);
    }

    static void copy_construct(deep::core::detail::expected_impl::any_storage_handler_parameter::copy_construct &&args) {
        any_storage_handler::create(*args.target_, *any_storage_handler::get_memory_block(*args.source_));
    }

    static void get_type_id(deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id &&args) {
        *args.id_ = deep::core::detail::expected_impl::error_type_information<T>::get_unique_id();
    }

    static void get_data_pointer(deep::core::detail::expected_impl::any_storage_handler_parameter::get_data_pointer &&args) {
        *args.pointer_ = any_storage_handler::get_memory_block(*args.storage_);
    }

    static void get_data_pointer(deep::core::detail::expected_impl::any_storage_handler_parameter::get_const_data_pointer &&args) {
        *args.pointer_ = any_storage_handler::get_memory_block(*args.storage_);
    }

    static void dump_value(deep::core::detail::expected_impl::any_storage_handler_parameter::dump &&args) {
        *args.total_bytes_ = deep::core::detail::expected_impl::error_type_information<T>::dump_error_info(*any_storage_handler::get_memory_block(*args.storage_),
                                                                                                           args.buffer_,
                                                                                                           args.buffer_size_);
    }

    static void handle(deep::core::detail::expected_impl::any_storage_handler_parameter &&param) {
        switch(param.get_action()) {
        case deep::core::detail::expected_impl::any_storage_handler_action::move_construct:
            any_storage_handler::move_construct(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct &&>(param));
            break;

        case deep::core::detail::expected_impl::any_storage_handler_action::copy_construct:
            any_storage_handler::copy_construct(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::copy_construct &&>(param));
            break;

        case deep::core::detail::expected_impl::any_storage_handler_action::destroy:
            any_storage_handler::destroy(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::destroy &&>(param));
            break;

        case deep::core::detail::expected_impl::any_storage_handler_action::get_type_id:
            any_storage_handler::get_type_id(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id &&>(param));
            break;

        case deep::core::detail::expected_impl::any_storage_handler_action::get_data_pointer:
            any_storage_handler::get_data_pointer(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::get_data_pointer &&>(param));
            break;

        case deep::core::detail::expected_impl::any_storage_handler_action::get_const_data_pointer:
            any_storage_handler::get_data_pointer(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::get_const_data_pointer &&>(param));
            break;

        case deep::core::detail::expected_impl::any_storage_handler_action::dump:
            any_storage_handler::dump_value(static_cast<deep::core::detail::expected_impl::any_storage_handler_parameter::dump &&>(param));
            break;
        }
    }
};

template <typename T>
using any_storage_handler_t = deep::core::detail::expected_impl::any_storage_handler<T>;

class any_error;

template <typename T> T *any_error_cast(deep::core::detail::expected_impl::any_error *) noexcept;
template <typename T> const T *any_error_cast(const deep::core::detail::expected_impl::any_error *) noexcept;

class DEEPBASE_CORE_VISIBILITY_HIDDEN any_error
{
public:
    constexpr any_error() noexcept = default;

    any_error(any_error &&other) noexcept
        : any_error()
    {
        if(other.has_value())
            other.storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(this->storage_, other.storage_));
    }

    any_error(const any_error &other)
        : any_error()
    {
        if(other.has_value())
            other.storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::copy_construct(this->storage_, other.storage_));
    }

    ~any_error() {
        this->reset();
    }

    template <
        typename T,
        typename VT = std::decay_t<T>,
        std::enable_if_t<
            !std::is_same<VT, any_error>::value && !deep::core::detail::expected_impl::is_in_place_type<VT>::value && std::is_copy_constructible<VT>::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit any_error(T &&value)
    {
        deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, std::forward<T>(value));
    }

    template <
        typename T,
        typename... Args,
        typename VT = std::decay_t<T>,
        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit any_error(deep::core::in_place_type_t<T>, Args &&... a)
    {
        deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, std::forward<Args>(a)...);
    }

    template <
        typename T,
        typename U,
        typename... Args,
        typename VT = std::decay_t<T>,
        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, std::initializer_list<U> &, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit any_error(deep::core::in_place_type_t<T>, std::initializer_list<U> ilist, Args &&... a)
    {
        deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, ilist, std::forward<Args>(a)...);
    }

    template <
        typename T,
        typename... Args,
        typename VT = std::decay_t<T>,
        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE VT &emplace(Args &&... a)
    {
        this->reset();
        return *deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, std::forward<Args>(a)...);
    }

    template <
        typename T,
        typename U,
        typename... Args,
        typename VT = std::decay_t<T>,
        std::enable_if_t<std::is_copy_constructible<VT>::value && std::is_constructible<VT, std::initializer_list<U> &, Args...>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE VT &emplace(std::initializer_list<U> ilist, Args &&... a)
    {
        this->reset();
        return *deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, ilist, std::forward<Args>(a)...);
    }

    void reset() noexcept
    {
        if(this->has_value())
            this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::destroy(this->storage_));
    }

    void swap(any_error &other) noexcept
    {
        if(this == &other)
            return;

        if(this->has_value() && other.has_value()) {
            deep::core::detail::expected_impl::any_storage tmp;

            this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(tmp, this->storage_));
            other.storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(this->storage_, other.storage_));
            tmp.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(other.storage_, tmp));
        } else if(this->has_value()) {
            this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(other.storage_, this->storage_));
        } else if(other.has_value()) {
            other.storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::move_construct(this->storage_, other.storage_));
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

    //std::uintptr_t get_unique_type_id() const noexcept {
    //    std::uintptr_t id = 0;
    //
    //    if(this->has_value())
    //        this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id(id));
    //
    //    return id;
    //}

    std::size_t dump(char *buffer, std::size_t buffer_size) const {
        if(!this->has_value())
            return 0;

        std::size_t total_bytes;

        this->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::dump(this->storage_, buffer, buffer_size, total_bytes));

        return total_bytes;
    }

    any_error &operator=(any_error &&other) noexcept {
        any_error(std::move(other)).swap(*this);
        return *this;
    }

    any_error &operator=(const any_error &other) {
        any_error(other).swap(*this);
        return *this;
    }

    template <
        typename T,
        typename VT = std::decay_t<T>,
        std::enable_if_t<!std::is_same<VT, any_error>::value && std::is_copy_constructible<VT>::value, int> = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE any_error &operator=(T &&value) {
        this->reset();
        deep::core::detail::expected_impl::any_storage_handler_t<VT>::create(this->storage_, std::forward<T>(value));
        return *this;
    }

private:
    template <typename T>
    friend T *deep::core::detail::expected_impl::any_error_cast(any_error *) noexcept;

    template <typename T>
    friend const T *deep::core::detail::expected_impl::any_error_cast(const any_error *) noexcept;


    deep::core::detail::expected_impl::any_storage storage_;
};

template <typename T, typename... Args>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE deep::core::detail::expected_impl::any_error make_any_error(Args &&... a)
{
    return deep::core::detail::expected_impl::any_error(deep::core::in_place_type_t<T>{}, std::forward<Args>(a)...);
}

template <typename T, typename U, typename... Args>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE deep::core::detail::expected_impl::any_error make_any_error(std::initializer_list<U> ilist, Args &&... a)
{
    return deep::core::detail::expected_impl::any_error(deep::core::in_place_type_t<T>{}, ilist, std::forward<Args>(a)...);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline T *any_error_cast(deep::core::detail::expected_impl::any_error *any) noexcept
{
    if(any == nullptr || !any->has_value())
        return nullptr;

    std::uintptr_t id;

    any->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id(id));

    if(id != deep::core::detail::expected_impl::error_type_information<T>::get_unique_id())
        return nullptr;

    void *ptr;

    any->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_data_pointer(any->storage_, ptr));

    return static_cast<T *>(ptr);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline const T *any_error_cast(const deep::core::detail::expected_impl::any_error *any) noexcept
{
    if(any == nullptr || !any->has_value())
        return nullptr;

    std::uintptr_t id;

    any->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_type_id(id));

    if(id != deep::core::detail::expected_impl::error_type_information<T>::get_unique_id())
        return nullptr;

    const void *ptr;

    any->storage_.handler_(deep::core::detail::expected_impl::any_storage_handler_parameter::get_const_data_pointer(any->storage_, ptr));

    return static_cast<const T *>(ptr);
}

} /* expected_impl */

class DEEPBASE_CORE_VISIBILITY_HIDDEN expected_error_handle
{
public:
    expected_error_handle() = delete;
    expected_error_handle(expected_error_handle &&) = default;
    expected_error_handle(const expected_error_handle &) = delete;
    ~expected_error_handle() = default;

    expected_error_handle &operator=(expected_error_handle &&) = default;
    expected_error_handle &operator=(const expected_error_handle &) = delete;

private:
    template <typename>
    friend class deep::core::expected;

    explicit expected_error_handle(deep::core::detail::expected_impl::any_error &&e)
        : error_(std::move(e))
    {
    }

    explicit expected_error_handle(const deep::core::detail::expected_impl::any_error &e)
        : error_(e)
    {
    }

    deep::core::detail::expected_impl::any_error error_;
};

} /* detail */

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE unexpected
{
    template <typename U>
    struct value_constructor_properties {
        static constexpr bool is_enabled = std::is_constructible<T, U &&>::value &&
                                           !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value &&
                                           !deep::core::detail::expected_impl::is_unexpected<deep::core::remove_cvref_t<U>>::value;

        static constexpr bool must_be_explicit = value_constructor_properties::is_enabled && !std::is_convertible<U &&, T>::value;
        static constexpr bool must_be_implicit = value_constructor_properties::is_enabled && std::is_convertible<U &&, T>::value;
    };

    /* Manter esta lista sincronizada com a lista do deep::core::expected */
    static_assert(!std::is_array<T>::value, "T cannot be an array");
    static_assert(!std::is_reference<T>::value, "T cannot be a reference");
    static_assert(!std::is_function<T>::value, "T cannot be a function");

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected(unexpected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected(const unexpected &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~unexpected() = default;

    template <typename U = T, std::enable_if_t<value_constructor_properties<U>::must_be_explicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(U &&value) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : value_(std::forward<U>(value))
    {
    }

    template <typename U = T, std::enable_if_t<value_constructor_properties<U>::must_be_implicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr unexpected(U &&value) noexcept(std::is_nothrow_constructible<T, U &&>::value)
        : value_(std::forward<U>(value))
    {
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(deep::core::in_place_t, Args &&... a) noexcept(std::is_nothrow_constructible<T, Args...>::value)
        : value_(std::forward<Args>(a)...)
    {
    }

    template <typename U, typename... Args, std::enable_if_t<std::is_constructible<T, std::initializer_list<U> &, Args &&...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr explicit unexpected(deep::core::in_place_t, std::initializer_list<U> ilist, Args &&... a) noexcept(std::is_nothrow_constructible<T, std::initializer_list<U> &, Args...>::value)
        : value_(ilist, std::forward<Args>(a)...)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &get_value() & noexcept {
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &get_value() const & noexcept {
        return this->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr T &&get_value() && noexcept {
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr const T &&get_value() const && noexcept {
        return std::move(this->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected &operator=(unexpected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr unexpected &operator=(const unexpected &) = default;

private:
    T value_;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected
{
    template <typename U>
    struct value_constructor_properties {
        static constexpr bool is_enabled = std::is_constructible<T, U &&>::value &&
                                           !std::is_same<deep::core::remove_cvref_t<U>, deep::core::in_place_t>::value &&
                                           !deep::core::detail::expected_impl::is_expected<deep::core::remove_cvref_t<U>>::value &&
                                           !deep::core::detail::expected_impl::is_unexpected<deep::core::remove_cvref_t<U>>::value;

        static constexpr bool must_be_explicit = value_constructor_properties::is_enabled && !std::is_convertible<U &&, T>::value;
        static constexpr bool must_be_implicit = value_constructor_properties::is_enabled && std::is_convertible<U &&, T>::value;
    };

    template <typename U>
    struct converting_void_constructor_properties {
        static constexpr bool is_enabled = std::is_void<U>::value && std::is_default_constructible<T>::value;
    };

    template <typename U, typename Q>
    struct converting_constructor_properties_impl {
        static constexpr bool is_enabled = !std::is_void<U>::value &&
                                           std::is_constructible<T, Q>::value &&
                                           !std::is_constructible<T, deep::core::expected<U> &>::value &&
                                           !std::is_constructible<T, const deep::core::expected<U> &>::value &&
                                           !std::is_constructible<T, deep::core::expected<U> &&>::value &&
                                           !std::is_constructible<T, const deep::core::expected<U> &&>::value &&
                                           !std::is_convertible<deep::core::expected<U> &, T>::value &&
                                           !std::is_convertible<const deep::core::expected<U> &, T>::value &&
                                           !std::is_convertible<deep::core::expected<U> &&, T>::value &&
                                           !std::is_convertible<const deep::core::expected<U> &&, T>::value;

        static constexpr bool must_be_explicit = converting_constructor_properties_impl::is_enabled && !std::is_convertible<Q, T>::value;
        static constexpr bool must_be_implicit = converting_constructor_properties_impl::is_enabled && std::is_convertible<Q, T>::value;
    };

    template <typename U>
    struct converting_move_constructor_properties : converting_constructor_properties_impl<U, U &&> {};

    template <typename U>
    struct converting_copy_constructor_properties : converting_constructor_properties_impl<U, const U &> {};

    template <typename U>
    struct perfect_forwarded_assignment_properties {
        static constexpr bool is_enabled = !deep::core::detail::expected_impl::is_expected<deep::core::remove_cvref_t<U>>::value &&
                                           !deep::core::detail::expected_impl::is_unexpected<deep::core::remove_cvref_t<U>>::value &&
                                           !deep::core::conjunction<std::is_scalar<T>, std::is_same<T, std::decay_t<U>>>::value &&
                                           std::is_constructible<T, U>::value &&
                                           std::is_assignable<T &, U>::value;
    };

    template <typename U>
    struct converting_void_assignment_properties {
        static constexpr bool is_enabled = std::is_void<U>::value && std::is_default_constructible<T>::value;
    };

    template <typename U, typename Q>
    struct converting_assignment_properties_impl {
        static constexpr bool is_enabled = !std::is_void<U>::value &&
                                           std::is_convertible<T, Q>::value &&
                                           std::is_assignable<T &, Q>::value &&
                                           !std::is_constructible<T, deep::core::expected<U> &>::value &&
                                           !std::is_constructible<T, const deep::core::expected<U> &>::value &&
                                           !std::is_constructible<T, deep::core::expected<U> &&>::value &&
                                           !std::is_constructible<T, const deep::core::expected<U> &&>::value &&
                                           !std::is_convertible<deep::core::expected<U> &, T>::value &&
                                           !std::is_convertible<const deep::core::expected<U> &, T>::value &&
                                           !std::is_convertible<deep::core::expected<U> &&, T>::value &&
                                           !std::is_convertible<const deep::core::expected<U> &&, T>::value &&
                                           !std::is_assignable<T &, deep::core::expected<U> &>::value &&
                                           !std::is_assignable<T &, const deep::core::expected<U> &>::value &&
                                           !std::is_assignable<T &, deep::core::expected<U> &&>::value &&
                                           !std::is_assignable<T &, const deep::core::expected<U> &&>::value;
    };

    template <typename U>
    struct converting_move_assignment_properties : converting_assignment_properties_impl<U, U &&> {};

    template <typename U>
    struct converting_copy_assignment_properties : converting_assignment_properties_impl<U, const U &> {};

    /* Manter esta lista sincronizada com a lista do deep::core::unexpected */
    static_assert(!std::is_array<T>::value, "T cannot be an array");
    static_assert(!std::is_reference<T>::value, "T cannot be a reference");
    static_assert(!std::is_function<T>::value, "T cannot be a function");

public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected() = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(const expected &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(deep::core::detail::expected_error_handle &&h)
    {
        this->emplace_error(std::move(h.error_));
    }

    template <typename U = T, std::enable_if_t<value_constructor_properties<U>::must_be_explicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(U &&value)
    {
        this->emplace_value(std::forward<U>(value));
    }

    template <typename U = T, std::enable_if_t<value_constructor_properties<U>::must_be_implicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(U &&value)
    {
        this->emplace_value(std::forward<U>(value));
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<T, Args...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(deep::core::in_place_t, Args &&... a)
    {
        this->emplace_value(std::forward<Args>(a)...);
    }

    template <typename U, typename... Args, std::enable_if_t<std::is_constructible<T, std::initializer_list<U> &, Args...>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(deep::core::in_place_t, std::initializer_list<U> ilist, Args &&... a)
    {
        this->emplace_value(ilist, std::forward<Args>(a)...);
    }

    template <typename U, std::enable_if_t<converting_move_constructor_properties<U>::must_be_explicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(deep::core::expected<U> &&other)
    {
        if(other.has_error())
            this->emplace_error(std::move(*other.get_any_error()));
        else
            this->emplace_value(std::move(*other.get_value()));
    }

    template <typename U, std::enable_if_t<converting_move_constructor_properties<U>::must_be_implicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::expected<U> &&other)
    {
        if(other.has_error())
            this->emplace_error(std::move(*other.get_any_error()));
        else
            this->emplace_value(std::move(*other.get_value()));
    }

    template <typename U, std::enable_if_t<converting_copy_constructor_properties<U>::must_be_explicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE explicit expected(const deep::core::expected<U> &other)
    {
        if(other.has_error())
            this->emplace_error(*other.get_any_error());
        else
            this->emplace_value(*other.get_value());
    }

    template <typename U, std::enable_if_t<converting_copy_constructor_properties<U>::must_be_implicit, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::expected<U> &other)
    {
        if(other.has_error())
            this->emplace_error(*other.get_any_error());
        else
            this->emplace_value(*other.get_value());
    }

    template <typename U, std::enable_if_t<converting_void_constructor_properties<U>::is_enabled, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::expected<U> &&other)
    {
        if(other.has_error())
            this->emplace_error(std::move(*other.get_any_error()));
        else
            this->emplace_value(U{});
    }

    template <typename U, std::enable_if_t<converting_void_constructor_properties<U>::is_enabled, int> = 0>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::expected<U> &other)
    {
        if(other.has_error())
            this->emplace_error(*other.get_any_error());
        else
            this->emplace_value(U{});
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::unexpected<E> &&u)
        : storage_(deep::core::in_place_index_t<2>{}, std::move(u.get_value()))
    {
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::unexpected<E> &u)
        : storage_(deep::core::in_place_index_t<2>{}, u.get_value())
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool has_error() const noexcept {
        return this->get_any_error() != nullptr;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T *get_value() noexcept {
        return deep::core::get_if<1>(&this->storage_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T *get_value() const noexcept {
        return deep::core::get_if<1>(&this->storage_);
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *get_error() noexcept {
        return deep::core::detail::expected_impl::any_error_cast<E>(this->get_any_error());
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE const E *get_error() const noexcept {
        return deep::core::detail::expected_impl::any_error_cast<E>(this->get_any_error());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS std::size_t dump_error(char *buffer, std::size_t buffer_size) const {
        auto any = this->get_any_error();

        if(any == nullptr)
            return 0;

        return any->dump(buffer, buffer_size);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_error_handle get_error_handle() const & {
        if(!this->has_error())
            deep::core::show_message_and_exit(1, "%s: expected<T> não possui um erro", __func__);

        return deep::core::detail::expected_error_handle(*this->get_any_error());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_error_handle get_error_handle() && {
        if(!this->has_error())
            deep::core::show_message_and_exit(1, "%s: expected<T> não possui um erro", __func__);

        return deep::core::detail::expected_error_handle(std::move(*this->get_any_error()));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T *operator->() noexcept {
        return this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T *operator->() const noexcept {
        return this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS T &operator*() {
        return *this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const T &operator*() const {
        return *this->get_value();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(const expected &) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(deep::core::detail::expected_error_handle &&h)
    {
        this->assign_error(std::move(h.error_));
        return *this;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<perfect_forwarded_assignment_properties<U>::is_enabled, expected &> operator=(U &&v)
    {
        this->assign_value(std::forward<U>(v));
        return *this;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<converting_move_assignment_properties<U>::is_enabled, expected &> operator=(deep::core::expected<U> &&other)
    {
        if(other.has_error())
            this->assign_error(std::move(*other.get_any_error()));
        else
            this->assign_value(std::move(*other.get_value()));

        return *this;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<converting_copy_assignment_properties<U>::is_enabled, expected &> operator=(const deep::core::expected<U> &other)
    {
        if(other.has_error())
            this->assign_error(*other.get_any_error());
        else
            this->assign_value(*other.get_value());

        return *this;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<converting_void_assignment_properties<U>::is_enabled, expected &> operator=(deep::core::expected<U> &&other)
    {
        if(other.has_error())
            this->assign_error(std::move(*other.get_any_error()));
        else
            this->assign_value(U{});

        return *this;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<converting_void_assignment_properties<U>::is_enabled, expected &> operator=(const deep::core::expected<U> &other)
    {
        if(other.has_error())
            this->assign_error(*other.get_any_error());
        else
            this->assign_value(U{});

        return *this;
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(deep::core::unexpected<E> &&u)
    {
        this->assign_error(std::move(u.get_value()));
        return *this;
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(const deep::core::unexpected<E> &u)
    {
        this->assign_error(u.get_value());
        return *this;
    }

private:
    template <typename>
    friend class deep::core::expected;

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void emplace_value(Args &&... a) {
        this->storage_.template emplace<1>(std::forward<Args>(a)...);
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void assign_value(U &&v) {
        if(this->has_error())
            this->emplace_value(std::forward<U>(v));
        else
            *this->get_value() = std::forward<U>(v);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void emplace_error(Args &&... a) {
        this->storage_.template emplace<2>(std::forward<Args>(a)...);
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE void assign_error(E &&error) {
        if(this->has_error())
            *this->get_any_error() = std::forward<E>(error);
        else
            this->emplace_error(std::forward<E>(error));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_impl::any_error *get_any_error() noexcept {
        return deep::core::get_if<2>(&this->storage_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const deep::core::detail::expected_impl::any_error *get_any_error() const noexcept {
        return deep::core::get_if<2>(&this->storage_);
    }

    deep::core::variant<deep::core::monostate, T, deep::core::detail::expected_impl::any_error> storage_;
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<void>
{
public:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected() = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(const expected &) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~expected() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected(deep::core::detail::expected_error_handle &&h)
        : storage_(std::move(h.error_))
    {
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::expected<U> &&e)
        : expected()
    {
        if(e.has_error())
            this->storage_ = std::move(*e.get_any_error());
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::expected<U> &e)
        : expected()
    {
        if(e.has_error())
            this->storage_ = *e.get_any_error();
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(deep::core::unexpected<E> &&u)
        : storage_(std::move(u.get_value()))
    {
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected(const deep::core::unexpected<E> &u)
        : storage_(u.get_value())
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool has_error() const noexcept {
        return this->storage_.has_value();
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE E *get_error() noexcept {
        return deep::core::detail::expected_impl::any_error_cast<E>(this->get_any_error());
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE const E *get_error() const noexcept {
        return deep::core::detail::expected_impl::any_error_cast<E>(this->get_any_error());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS std::size_t dump_error(char *buffer, std::size_t buffer_size) const {
        return this->storage_.dump(buffer, buffer_size);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_error_handle get_error_handle() const & {
        if(!this->has_error())
            deep::core::show_message_and_exit(1, "%s: expected<T> não possui um erro", __func__);

        return deep::core::detail::expected_error_handle(this->storage_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS deep::core::detail::expected_error_handle get_error_handle() && {
        if(!this->has_error())
            deep::core::show_message_and_exit(1, "%s: expected<T> não possui um erro", __func__);

        return deep::core::detail::expected_error_handle(std::move(this->storage_));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(expected &&) = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(const expected &) = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS expected &operator=(deep::core::detail::expected_error_handle &&h)
    {
        this->storage_ = std::move(h.error_);
        return *this;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(deep::core::expected<U> &&other)
    {
        if(other.has_error())
            this->storage_ = std::move(*other.get_any_error());
        else
            this->storage_.reset();

        return *this;
    }

    template <typename U>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(const deep::core::expected<U> &other)
    {
        if(other.has_error())
            this->storage_ = *other.get_any_error();
        else
            this->storage_.reset();

        return *this;
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(deep::core::unexpected<E> &&u)
    {
        this->storage_ = std::move(u.get_value());
        return *this;
    }

    template <typename E>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE expected &operator=(const deep::core::unexpected<E> &u)
    {
        this->storage_ = u.get_value();
        return *this;
    }

private:
    template <typename>
    friend class deep::core::expected;

    deep::core::detail::expected_impl::any_error *get_any_error() noexcept {
        if(this->has_error())
            return &this->storage_;

        return nullptr;
    }

    const deep::core::detail::expected_impl::any_error *get_any_error() const noexcept {
        if(this->has_error())
            return &this->storage_;

        return nullptr;
    }

    deep::core::detail::expected_impl::any_error storage_;
};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<const void> : public deep::core::expected<void> {};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<volatile void> : public deep::core::expected<void> {};

template <>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE expected<const volatile void> : public deep::core::expected<void> {};

template <typename T, typename... Args>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline constexpr deep::core::unexpected<T> make_unexpected(Args &&... a) noexcept(std::is_nothrow_constructible<deep::core::unexpected<T>, Args...>::value)
{
    return deep::core::unexpected<T>(deep::core::in_place_t{}, std::forward<Args>(a)...);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace std {

inline void swap(deep::core::detail::expected_impl::any_error &a, deep::core::detail::expected_impl::any_error &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEPBASE_CORE_EXPECTED_HPP_INCLUDED */
