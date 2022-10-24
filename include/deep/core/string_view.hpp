#ifndef DEEP_CORE_STRINGVIEW_HPP_INCLUDED
#define DEEP_CORE_STRINGVIEW_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/math.hpp"
#include "deep/core/show_message_and_exit.hpp"
#include "deep/core/detail/str_len.hpp"

#include <type_traits>
#include <iterator>
#include <string>
#include <cstring>
#include <limits>
#include <ostream>

#if __cplusplus >= 201703L
#define CONSTEXPR_AFTER_CXX14 constexpr
#else
#define CONSTEXPR_AFTER_CXX14
#endif

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_HIDDEN string_view
{
public:
    using value_type = char;
    using const_pointer = const value_type*;
    using pointer = value_type*;
    using const_reference = const value_type&;
    using reference = value_type&;
    using const_iterator = const_pointer;
    using iterator = const_iterator;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using reverse_iterator = const_reverse_iterator;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    static constexpr string_view::size_type npos = string_view::size_type(-1);

    constexpr string_view() noexcept : data_{nullptr}, size_{0} {}
    string_view(const std::string &str) noexcept : data_{str.data()}, size_{str.size()} {}
    constexpr string_view(const char *str, string_view::size_type size) noexcept : data_{str}, size_{size} {}
    constexpr string_view(const char *str) noexcept : data_{str}, size_{deep::core::detail::str_len(str)} {}
    constexpr string_view(const string_view &other) noexcept = default;
    ~string_view() = default;

    constexpr string_view::const_iterator begin() const noexcept
    {
        return this->cbegin();
    }

    constexpr string_view::const_iterator end() const noexcept
    {
        return this->cend();
    }

    constexpr string_view::const_iterator cbegin() const noexcept
    {
        return this->data_;
    }

    constexpr string_view::const_iterator cend() const noexcept
    {
        return this->data_ + this->size_;
    }

    CONSTEXPR_AFTER_CXX14 string_view::const_reverse_iterator rbegin() const noexcept
    {
        return string_view::const_reverse_iterator(this->cend());
    }

    CONSTEXPR_AFTER_CXX14 string_view::const_reverse_iterator rend() const noexcept
    {
        return string_view::const_reverse_iterator(this->cbegin());
    }

    CONSTEXPR_AFTER_CXX14 string_view::const_reverse_iterator crbegin() const noexcept
    {
        return string_view::const_reverse_iterator(this->cend());
    }

    CONSTEXPR_AFTER_CXX14 string_view::const_reverse_iterator crend() const noexcept
    {
        return string_view::const_reverse_iterator(this->cbegin());
    }

    constexpr string_view::const_reference operator[](string_view::size_type pos) const noexcept
    {
        return this->data_[pos];
    }

    constexpr string_view::const_reference front() const noexcept
    {
        return this->operator[](0);
    }

    constexpr string_view::const_reference back() const noexcept
    {
        return this->operator[](this->size() - 1);
    }

    constexpr string_view::const_pointer data() const noexcept
    {
        return this->data_;
    }

    constexpr string_view::size_type size() const noexcept
    {
        return this->size_;
    }

    constexpr string_view::size_type length() const noexcept
    {
        return this->size_;
    }

#if defined (_MSC_VER)
    _Check_return_ constexpr bool empty() const noexcept
#else
    constexpr bool __attribute__((warn_unused_result)) empty() const noexcept
#endif
    {
        return (this->size() == 0);
    }

    constexpr void remove_prefix(string_view::size_type n) noexcept
    {
        this->data_ = this->data_ + n;
        this->size_ -= n;
    }

    constexpr void remove_suffix(string_view::size_type n) noexcept
    {
        this->size_ -= n;
    }

    constexpr void swap(string_view &other) noexcept
    {
        const char *tmp_ptr = other.data();
        string_view::size_type tmp_size = other.size();

        other.data_ = this->data_;
        other.size_ = this->size_;

        this->data_ = tmp_ptr;
        this->size_ = tmp_size;
    }

    string_view::size_type copy(char *dest, string_view::size_type count, string_view::size_type pos = 0) const noexcept
    {
        if (pos > this->size())
            deep::core::show_message_and_exit("[string_view]: copy - posição maior que tamanho da string.", 1);

        string_view::size_type len = this->size() - pos;
        if (len > count)
            len = count;

        std::memcpy(dest, this->data() + pos, len);
        return len;
    }

    string_view substr(string_view::size_type pos = 0, string_view::size_type size = string_view::npos) const noexcept
    {
        if (pos > this->size())
            deep::core::show_message_and_exit("[string_view]: substr - posição maior que tamanho da string.", 1);

        string_view::size_type substr_size = this->size() - pos;
        if (substr_size > size)
            substr_size = size;

        return {this->data_ + pos, substr_size};
    }

    constexpr int compare(string_view other) const noexcept
    {
        string_view::size_type size = this->size();

        if (other.size() < size)
            size = other.size();

        for (std::size_t i = 0; i < size; i ++) {
            if (this->data_[i] > other.data_[i])
                return 1;
            else if (this->data_[i] < other.data_[i])
                return -1;
        }

        if (this->size() > other.size())
            return 1;
        else if (this->size() < other.size())
            return -1;

        return 0;
    }

    int compare(string_view::size_type pos1, string_view::size_type count1, string_view other) const noexcept
    {
        return this->substr(pos1, count1).compare(other);
    }

    int compare(string_view::size_type pos1, string_view::size_type count1, string_view other, string_view::size_type pos2, string_view::size_type count2) const noexcept
    {
        return this->substr(pos1, count1).compare(other.substr(pos2, count2));
    }

    CONSTEXPR_AFTER_CXX14 int compare(const char *s) const noexcept
    {
        return this->compare(string_view(s));
    }

    int compare(string_view::size_type pos1, string_view::size_type count1, const char *s) const noexcept
    {
        return this->substr(pos1, count1).compare(string_view(s));
    }

    int compare(string_view::size_type pos1, string_view::size_type count1, const char *s, string_view::size_type count2) const noexcept
    {
        return this->substr(pos1, count1).compare(string_view(s, count2));
    }

    constexpr bool starts_with(string_view other) const noexcept
    {
        return (this->size() >= other.size() && (this->compare(0, other.size(), other) == 0));
    }

    constexpr bool starts_with(char c) const noexcept
    {
        return (this->front() == c);
    }

    constexpr bool starts_with(const char *s) const noexcept
    {
        deep::core::string_view v(s);
        return this->starts_with(v);
    }

    constexpr bool ends_with(string_view other) const noexcept
    {
        return (this->size() >= other.size() && (this->compare(this->size() - other.size(), other.size(), other) == 0));
    }

    constexpr bool ends_with(char c) const noexcept
    {
        return (this->back() == c);
    }

    constexpr bool ends_with(const char *s) const noexcept
    {
        deep::core::string_view v(s);
        return this->ends_with(v);
    }

    /* TODO: find de strings */
    constexpr string_view::size_type find(char c, string_view::size_type pos = 0) const noexcept
    {
        if (this->size() < 1)
            return string_view::npos;

        for (; pos < this->size(); pos++) {
            if (this->data_[pos] == c)
                return pos;
        }

        return string_view::npos;
    }

    constexpr string_view::size_type rfind(char c, string_view::size_type pos = string_view::npos) const noexcept
    {
        if (this->size() < 1)
            return string_view::npos;

        if (pos < this->size())
            pos++;
        else
            pos = this->size();

        while (pos != 0) {
            if (this->data_[--pos] == c)
                return pos;
        }

        return string_view::npos;
    }

    constexpr string_view::size_type find_first_of(char c, string_view::size_type pos = 0) const noexcept
    {
        return this->find(c, pos);
    }

    constexpr string_view::size_type find_last_of(char c, string_view::size_type pos = string_view::npos) const noexcept
    {
        return this->rfind(c, pos);
    }

    constexpr string_view::size_type find_first_not_of(char c, string_view::size_type pos = 0) const noexcept
    {
        if (this->size() < 1)
            return string_view::npos;

        for (; pos < this->size(); pos++) {
            if (this->data_[pos] != c)
                return pos;
        }

        return string_view::npos;
    }

    constexpr string_view::size_type find_last_not_of(char c, string_view::size_type pos = string_view::npos) const noexcept
    {
        if (this->size() < 1)
            return string_view::npos;

        if (pos < this->size())
            pos++;
        else
            pos = this->size();

        while (pos != 0) {
            if (this->data_[--pos] != c)
                return pos;
        }

        return string_view::npos;
    }


    constexpr string_view &operator=(const string_view &other) noexcept = default;

    operator std::string () const {
        return std::string(this->data_, this->size_);
    }

private:
    DEEPBASE_CORE_VISIBILITY_HIDDEN friend inline std::ostream &operator<<(std::ostream &os, deep::core::string_view sv) {
        while(sv.size_ > 0) {
            std::streamsize block_size;

            if(deep::core::add_overflow(&block_size, sv.size_, 0))
                block_size = std::numeric_limits<decltype(block_size)>::max();

            os.write(sv.data_, block_size);

            sv.size_ -= block_size;
            sv.data_ += block_size;
        }

        return os;
    }

    string_view::const_pointer data_;
    string_view::size_type size_;
};

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator==(deep::core::string_view lhs, deep::core::string_view rhs) noexcept
{
    return (lhs.compare(rhs) == 0);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator==(deep::core::string_view lhs, const char *c) noexcept
{
    return (lhs.compare(c) == 0);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator==(const char *c, deep::core::string_view rhs) noexcept
{
    return (rhs.compare(c) == 0);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator!=(deep::core::string_view lhs, deep::core::string_view rhs) noexcept
{
    return !(lhs == rhs);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator!=(deep::core::string_view lhs, const char *c) noexcept
{
    return !(lhs == c);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator!=(const char *c, deep::core::string_view rhs) noexcept
{
    return !(c == rhs);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator>(deep::core::string_view lhs, deep::core::string_view rhs) noexcept
{
    return (lhs.compare(rhs) > 0);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator>(deep::core::string_view lhs, const char *c) noexcept
{
    return (lhs.compare(c) > 0);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator>(const char *c, deep::core::string_view rhs) noexcept
{
    return (rhs.compare(c) < 0);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator<(deep::core::string_view lhs, deep::core::string_view rhs) noexcept
{
    return (lhs.compare(rhs) < 0);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator<(deep::core::string_view lhs, const char *c) noexcept
{
    return (lhs.compare(c) < 0);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator<(const char *c, deep::core::string_view rhs) noexcept
{
    return (rhs.compare(c) > 0);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator>=(deep::core::string_view lhs, deep::core::string_view rhs) noexcept
{
    return !(lhs < rhs);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator>=(deep::core::string_view lhs, const char *c) noexcept
{
    return !(lhs < c);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator>=(const char *c, deep::core::string_view rhs) noexcept
{
    return !(c < rhs);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator<=(deep::core::string_view lhs, deep::core::string_view rhs) noexcept
{
    return !(lhs > rhs);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator<=(deep::core::string_view lhs, const char *c) noexcept
{
    return !(lhs > c);
}

DEEPBASE_CORE_VISIBILITY_HIDDEN inline bool operator<=(const char *c, deep::core::string_view rhs) noexcept
{
    return !(c > rhs);
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#undef CONSTEXPR_AFTER_CXX14

#endif /* DEEP_CORE_STRINGVIEW_HPP_INCLUDED */
