#ifndef __DEEPFW_CORE_DETAIL_ITERATOR_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_ITERATOR_HPP_INCLUDED

#include "deep/core/detail/config.hpp"

#include <iterator>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class byte_array;

namespace detail {

template <typename Iterator>
class iterator_wrapper
{
public:
    using iterator_type     = Iterator;
    using iterator_category = typename std::iterator_traits<iterator_type>::iterator_category;
    using value_type        = typename std::iterator_traits<iterator_type>::value_type;
    using difference_type   = typename std::iterator_traits<iterator_type>::difference_type;
    using pointer           = typename std::iterator_traits<iterator_type>::pointer;
    using reference         = typename std::iterator_traits<iterator_type>::reference;

    iterator_wrapper() noexcept
        : it_{}
    {
    }

    template <typename U>
    iterator_wrapper(const iterator_wrapper<U> &other, typename std::enable_if_t<
                                                                    std::is_convertible<
                                                                        U,
                                                                        iterator_type
                                                                    >::value
                                                                > * = nullptr) noexcept
        : it_{other.base()}
    {
    }

    iterator_wrapper(const iterator_wrapper &other) noexcept
        : it_{other.base()}
    {
    }

    ~iterator_wrapper() {}

    iterator_type base() const {
        return this->it_;
    }

    reference operator*() const noexcept {
        return *this->it_;
    }

    pointer operator->() const noexcept {
        return std::addressof(*this->it_);
    }

    iterator_wrapper &operator++() noexcept {
        ++this->it_;
        return *this;
    }

    iterator_wrapper operator++(int) noexcept {
        iterator_wrapper tmp{*this};
        ++(*this);
        return tmp;
    }

    iterator_wrapper operator+(difference_type n) const noexcept {
        iterator_wrapper tmp{*this};
        tmp += n;
        return tmp;
    }

    iterator_wrapper operator+=(difference_type n) noexcept {
        this->it_ += n;
        return *this;
    }

    iterator_wrapper &operator--() noexcept {
        --this->it_;
        return *this;
    }

    iterator_wrapper &operator--(int) noexcept {
        iterator_wrapper tmp{*this};
        --(*this);
        return tmp;
    }

    iterator_wrapper operator-(difference_type n) const noexcept {
        iterator_wrapper tmp{*this};
        tmp -= n;
        return tmp;
    }

    iterator_wrapper operator-=(difference_type n) noexcept {
        this->it_ -= n;
        return *this;
    }

    reference operator[](difference_type n) const noexcept {
        return this->it_[n];
    }

    iterator_wrapper &operator=(const iterator_wrapper &other) noexcept {
        this->it_ = other.base();
        return *this;
    }

private:
    friend class deep::core::byte_array;

    explicit iterator_wrapper(const iterator_type &it) noexcept
        : it_{it}
    {
    }

    iterator_type it_;
};

template <typename Iterator>
inline bool operator==(const deep::core::detail::iterator_wrapper<Iterator> &lhs, const deep::core::detail::iterator_wrapper<Iterator> &rhs) noexcept {
    return lhs.base() == rhs.base();
}

template <typename IterA, typename IterB>
inline bool operator==(const deep::core::detail::iterator_wrapper<IterA> &lhs, const deep::core::detail::iterator_wrapper<IterB> &rhs) noexcept {
    return lhs.base() == rhs.base();
}

template <typename Iterator>
inline bool operator!=(const deep::core::detail::iterator_wrapper<Iterator> &lhs, const deep::core::detail::iterator_wrapper<Iterator> &rhs) noexcept {
    return !(lhs == rhs);
}

template <typename IterA, typename IterB>
inline bool operator!=(const deep::core::detail::iterator_wrapper<IterA> &lhs, const deep::core::detail::iterator_wrapper<IterB> &rhs) noexcept {
    return !(lhs == rhs);
}

template <typename Iterator>
inline bool operator<(const deep::core::detail::iterator_wrapper<Iterator> &lhs, const deep::core::detail::iterator_wrapper<Iterator> &rhs) noexcept {
    return lhs.base() < rhs.base();
}

template <typename IterA, typename IterB>
inline bool operator<(const deep::core::detail::iterator_wrapper<IterA> &lhs, const deep::core::detail::iterator_wrapper<IterB> &rhs) noexcept {
    return lhs.base() < rhs.base();
}

template <typename Iterator>
inline bool operator>(const deep::core::detail::iterator_wrapper<Iterator> &lhs, const deep::core::detail::iterator_wrapper<Iterator> &rhs) noexcept {
    return rhs.base() < lhs.base();
}

template <typename IterA, typename IterB>
inline bool operator>(const deep::core::detail::iterator_wrapper<IterA> &lhs, const deep::core::detail::iterator_wrapper<IterB> &rhs) noexcept {
    return rhs.base() < lhs.base();
}

template <typename Iterator>
inline bool operator<=(const deep::core::detail::iterator_wrapper<Iterator> &lhs, const deep::core::detail::iterator_wrapper<Iterator> &rhs) noexcept {
    return !(lhs.base() > rhs.base());
}

template <typename IterA, typename IterB>
inline bool operator<=(const deep::core::detail::iterator_wrapper<IterA> &lhs, const deep::core::detail::iterator_wrapper<IterB> &rhs) noexcept {
    return !(lhs.base() > rhs.base());
}

template <typename Iterator>
inline bool operator>=(const deep::core::detail::iterator_wrapper<Iterator> &lhs, const deep::core::detail::iterator_wrapper<Iterator> &rhs) noexcept {
    return !(lhs.base() < rhs.base());
}

template <typename IterA, typename IterB>
inline bool operator>=(const deep::core::detail::iterator_wrapper<IterA> &lhs, const deep::core::detail::iterator_wrapper<IterB> &rhs) noexcept {
    return !(lhs.base() < rhs.base());
}

template <typename IterA, typename IterB>
inline auto operator-(const deep::core::detail::iterator_wrapper<IterA> &a, const deep::core::detail::iterator_wrapper<IterB> &b) noexcept {
    return a.base() - b.base();
}

template <typename Iterator>
inline deep::core::detail::iterator_wrapper<Iterator> operator+(typename deep::core::detail::iterator_wrapper<Iterator>::difference_type n,
                                                                  deep::core::detail::iterator_wrapper<Iterator> it) noexcept
{
    it += n;
    return it;
}

template <typename Iterator>
inline Iterator unwrap_iterator(Iterator it)
{
    return it;
}

template <typename Iterator>
inline Iterator unwrap_iterator(deep::core::detail::iterator_wrapper<Iterator> it)
{
    return it.base();
}

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_DETAIL_ITERATOR_HPP_INCLUDED */
