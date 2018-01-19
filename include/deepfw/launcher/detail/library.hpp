#ifndef __DEEPFW_LAUNCHER_DETAIL_LIBRARY_HPP_INCLUDED
#define __DEEPFW_LAUNCHER_DETAIL_LIBRARY_HPP_INCLUDED

#include "deepfw/launcher/detail/config.hpp"

#include "deepfw/core/result_status.hpp"

#include <string>
#include <utility>
#include <type_traits>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace launcher {
namespace detail {

class DEEPFW_LAUNCHERLIBRARY_PRIVATE library
{
public:
    explicit library(const std::string &name);
    library(library &&other) noexcept;
    library(const library &) = delete;
    ~library();

    bool is_loaded() const noexcept;

    void swap(library &other) noexcept;
    bool load(deepfw::core::result_status &rs) noexcept;
    void unload() noexcept;

    template <typename F>
    std::enable_if_t<std::is_function<F>::value, std::add_pointer_t<F>> resolve(const std::string &name) const noexcept {
        return reinterpret_cast<std::add_pointer_t<F>>(this->resolve_impl(name));
    }

    library &operator=(library &&other) noexcept;
    library &operator=(const library &) = delete;

private:
    void *resolve_impl(const std::string &name) const noexcept;

    void *handle_;
    std::string name_;
};

} /* detail */
} /* launcher */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

namespace std {

inline void swap(deepfw::launcher::detail::library &a, deepfw::launcher::detail::library &b) noexcept {
    a.swap(b);
}

} /* std */

#endif /* __DEEPFW_LAUNCHER_DETAIL_LIBRARY_HPP_INCLUDED */
