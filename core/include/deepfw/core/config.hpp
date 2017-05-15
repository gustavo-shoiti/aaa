#ifndef __DEEPFW_CORE_CONFIG_HPP_INCLUDED
#define __DEEPFW_CORE_CONFIG_HPP_INCLUDED

namespace deepfw {
namespace core {

struct nullptr_t
{
    struct __safe_bool { int member_; };

    inline nullptr_t() /* [C++11]: noexcept, constexpr */ : ptr_(0) {}
    inline nullptr_t(int __safe_bool::*) /* [C++11]: noexcept, constexpr */ : ptr_(0) {}

    inline operator int __safe_bool::*() const /* [C++11]: noexcept, constexpr */  {
        return 0;
    }

    template <typename T>
    inline operator T*() const /* [C++11]: noexcept, constexpr */  {
        return 0;
    }

    template <typename R, typename T>
    inline operator R T::*() const /* [C++11]: noexcept, constexpr */ {
        return 0;
    }

    friend inline bool operator==(nullptr_t, nullptr_t) /* [C++11]: noexcept, constexpr */  {
        return true;
    }

    friend inline bool operator!=(nullptr_t, nullptr_t) /* [C++11]: noexcept, constexpr */  {
        return false;
    }

    void *ptr_;
};

static inline deepfw::core::nullptr_t get_nullptr() /* [C++11]: noexcept, constexpr */
{
    return deepfw::core::nullptr_t();
}

}
}

#define DEEPFW_NOEXCEPT throw()
#define DEEPFW_NULLPTR deepfw::core::get_nullptr()
#define DEEPFW_NULLPTR_T deepfw::core::nullptr_t

#endif /* __DEEPFW_CORE_CONFIG_HPP_INCLUDED */
