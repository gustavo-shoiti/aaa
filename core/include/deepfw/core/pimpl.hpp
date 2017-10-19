#ifndef __DEEPFW_CORE_PIMPL_HPP_INCLUDED
#define __DEEPFW_CORE_PIMPL_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/zero_initialized_storage.hpp"

#include <type_traits>
#include <utility>
#include <cstring>
#include <new>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {
namespace pimpl {

struct data
{
    static constexpr std::size_t storage_size = sizeof(void *);
    static constexpr std::size_t storage_alignment = alignof(void *);

    constexpr data() noexcept {}

    data(data &&) = delete;
    data(const data &) = delete;

    data &operator=(data &&) = delete;
    data &operator=(const data &) = delete;

    deepfw::core::zero_initialized_storage<storage_size, storage_alignment>::type storage_;
};

namespace detail {

template <typename T, bool UseInplaceStorage = (sizeof(std::decay_t<T>) <= deepfw::core::pimpl::data::storage_size) &&
                                               (alignof(std::decay_t<T>) <= deepfw::core::pimpl::data::storage_alignment)>
class data_handler;

template <typename T>
class data_handler<T, false>
{
public:
    template <typename... Args>
    static std::enable_if_t<std::is_constructible<T, Args&&...>::value> construct(deepfw::core::pimpl::data &d, Args&&... a) {
        data_handler::set_pointer(d, new T{std::forward<Args>(a)...});
    }

    static void destruct(deepfw::core::pimpl::data &d) noexcept(std::is_nothrow_destructible<T>::value) {
        delete data_handler::get_pointer(d);
        data_handler::set_pointer(d, nullptr);
    }

    static T *get(deepfw::core::pimpl::data &d) noexcept {
        return data_handler::get_pointer(d);
    }

    static const T *get(const deepfw::core::pimpl::data &d) noexcept {
        return data_handler::get_pointer(d);
    }

private:
    static T *get_pointer(const deepfw::core::pimpl::data &d) noexcept {
        T *p;
        std::memcpy(&p, &d.storage_, sizeof(p));
        return p;
    }

    static void set_pointer(deepfw::core::pimpl::data &d, T *p) noexcept {
        std::memcpy(&d.storage_, p, sizeof(p));
    }
};

template <typename T>
class data_handler<T, true>
{
public:
    template <typename... Args>
    static std::enable_if_t<std::is_constructible<T, Args&&...>::value> construct(deepfw::core::pimpl::data &d, Args&&... a) noexcept(std::is_nothrow_constructible<T, Args&&...>::value) {
        new (reinterpret_cast<void *>(&d.storage_)) T{std::forward<Args>(a)...};
    }

    static void destruct(deepfw::core::pimpl::data &d) noexcept(std::is_nothrow_destructible<T>::value) {
        data_handler::get(d)->~T();
    }

    static T *get(deepfw::core::pimpl::data &d) noexcept {
        return reinterpret_cast<T *>(&d.storage_);
    }

    static const T *get(const deepfw::core::pimpl::data &d) noexcept {
        return reinterpret_cast<const T *>(&d.storage_);
    }
};

} /* detail */

template <typename T, typename... Args>
inline T &construct(deepfw::core::pimpl::data &d, Args&&... a) noexcept(noexcept(deepfw::core::pimpl::detail::data_handler<T>::construct(d, std::forward<Args>(a)...)))
{
    static_assert(!std::is_reference<T>::value, "T não pode ser uma referência");
    static_assert(!std::is_member_pointer<T>::value, "T não pode ser um ponteiro para um atributo/método");
    static_assert(!std::is_function<T>::value, "T não pode ser uma função");
    static_assert(!std::is_array<T>::value, "T não pode ser um array");
    static_assert(!(std::is_pointer<T>::value && std::is_function<std::remove_pointer_t<T>>::value), "T não pode ser um ponteiro de função");

    deepfw::core::pimpl::detail::data_handler<T>::construct(d, std::forward<Args>(a)...);

    return *deepfw::core::pimpl::detail::data_handler<T>::get(d);
}

template <typename T>
inline void destruct(deepfw::core::pimpl::data &d) noexcept(noexcept(deepfw::core::pimpl::detail::data_handler<T>::destruct(d)))
{
    deepfw::core::pimpl::detail::data_handler<T>::destruct(d);
}

template <typename T>
inline decltype(auto) get(deepfw::core::pimpl::data &d) noexcept
{
    return *deepfw::core::pimpl::detail::data_handler<T>::get(d);
}

template <typename T>
inline decltype(auto) get(const deepfw::core::pimpl::data &d) noexcept
{
    return *deepfw::core::pimpl::detail::data_handler<T>::get(d);
}

} /* pimpl */
} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#define DEEPFW_D(_m_Type, _m_Data) \
    decltype(auto) d = deepfw::core::pimpl::get<_m_Type>(_m_Data)

#endif /* __DEEPFW_CORE_PIMPL_HPP_INCLUDED */
