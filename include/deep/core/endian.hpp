#ifndef DEEP_CORE_ENDIAN_HPP_INCLUDED
#define DEEP_CORE_ENDIAN_HPP_INCLUDED

#include "deep/core/config.h"

#include <array>
#include <cstring>
#include <cstdint>

namespace {

template <typename T> T swap_bytes(T) noexcept;

template <>
inline std::uint8_t swap_bytes(std::uint8_t n) noexcept {
    return n;
}

template <>
inline std::uint16_t swap_bytes(std::uint16_t n) noexcept {
    return __builtin_bswap16(n);
}

template <>
inline std::uint32_t swap_bytes(std::uint32_t n) noexcept {
    return __builtin_bswap32(n);
}

template <>
inline std::uint64_t swap_bytes(std::uint64_t n) noexcept {
    return __builtin_bswap64(n);
}

template <typename T>
inline T from_unaligned(const void *src) noexcept {
    T dest;
    std::memcpy(&dest, src, sizeof(T));
    return dest;
}

template <typename T>
inline void to_unaligned(void *dest, T src) noexcept {
    std::memcpy(dest, &src, sizeof(T));
}

}

/*
 * Esta implementação foi feita completamente em um arquivo cabeçalho,
 * logo não altera o .so da biblioteca e nem seus símbolos.
 * Alterações neste arquivo não causarão incompatibilidade com programas
 * que utilizam esta biblioteca de maneira compartilhada. A incompatibilidade
 * poderá ocorrer na compilação de programas (que utilizam as funções
 * implementadas aqui) com versões novas/diferentes deste arquivo.
 * */
namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace endian {

#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
template <typename T>
std::enable_if_t<std::is_integral<T>::value && std::is_unsigned<T>::value, T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline from_big_endian(const void *src) noexcept
{
    return detail::from_unaligned<T>(src);
}

template <typename T>
std::enable_if_t<std::is_integral<T>::value && std::is_unsigned<T>::value, T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline from_little_endian(const void *src) noexcept
{
    return detail::swap_bytes(detail::from_unaligned<T>(src));
}

template <typename T>
std::enable_if_t<std::is_integral<T>::value && std::is_unsigned<T>::value, void>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline to_big_endian(void *dest, T src) noexcept
{
    detail::to_unaligned(dest, src);
}

template <typename T>
std::enable_if_t<std::is_integral<T>::value && std::is_unsigned<T>::value, void>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline to_little_endian(void *dest, T src) noexcept
{
    detail::to_unaligned(dest, detail::swap_bytes(src));
}

#elif __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
template <typename T>
std::enable_if_t<std::is_integral<T>::value && std::is_unsigned<T>::value, T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline from_big_endian(const void *src)
{
    return swap_bytes(from_unaligned<T>(src));
}

template <typename T>
std::enable_if_t<std::is_integral<T>::value && std::is_unsigned<T>::value, T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline from_little_endian(const void *src) noexcept
{
    return from_unaligned<T>(src);
}

template <typename T>
std::enable_if_t<std::is_integral<T>::value && std::is_unsigned<T>::value, void>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline to_big_endian(void *dest, T src) noexcept
{
    to_unaligned(dest, swap_bytes(src));
}

template <typename T>
std::enable_if_t<std::is_integral<T>::value && std::is_unsigned<T>::value, void>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline to_little_endian(void *dest, T src) noexcept
{
    to_unaligned(dest, src);
}

#else
#error  "Não implementado para essa plataforma"
#endif

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline T from_big_endian(const std::array<std::uint8_t, sizeof(T)> &src) noexcept
{
    return from_big_endian<T>(src.data());
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline T from_little_endian(const std::array<std::uint8_t, sizeof(T)> &src) noexcept
{
    return from_little_endian<T>(src.data());
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline void to_big_endian(std::array<std::uint8_t, sizeof(T)> &dest, T src) noexcept
{
    to_big_endian(dest.data(), src);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline void to_little_endian(std::array<std::uint8_t, sizeof(T)> &dest, T src) noexcept
{
    to_little_endian(dest.data(), src);
}

} /* endian */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_ENDIAN_HPP_INCLUDED */
