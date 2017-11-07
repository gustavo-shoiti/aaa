#ifndef __DEEPFW_CORE_SMALL_STRING_HPP_INCLUDED
#define __DEEPFW_CORE_SMALL_STRING_HPP_INCLUDED

#include "deepfw/core/integer_sequence.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class small_string
{
public:
    template <std::size_t N>
    constexpr small_string(const char (&str)[N]) noexcept
        : small_string(str, typename deepfw::core::make_index_sequence<N>::type{})
    {
    }

    constexpr const char *get_data() const noexcept {
        return this->data_;
    }

    constexpr std::size_t get_length() const noexcept {
        return this->length_;
    }

    std::string to_string() const {
        return std::string{this->data_, this->data_ + this->length_};
    }

    constexpr char operator[](std::size_t n) const noexcept {
        return this->data_[n];
    }

private:
    template <std::size_t N, std::size_t... I>
    constexpr small_string(const char (&str)[N], deepfw::core::index_sequence<I...>) noexcept
        : data_{str[I]...},
          length_{N - 1}
    {
    }

    const char data_[16];
    const std::size_t length_;
};

} /* deepfw */
DEEPFW_VERSIONNAMESPACE_END
} /* core */

#endif /* __DEEPFW_CORE_SMALL_STRING_HPP_INCLUDED */
