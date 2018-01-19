#include "deepfw/launcher/detail/library.hpp"

#include <dlfcn.h>

deepfw::launcher::detail::library::library(const std::string &name)
    : handle_{nullptr},
      name_{name}
{
}

deepfw::launcher::detail::library::library(deepfw::launcher::detail::library &&other) noexcept
    : handle_{other.handle_},
      name_{std::move(other.name_)}
{
    other.handle_ = nullptr;
}

deepfw::launcher::detail::library::~library()
{
    if(this->is_loaded())
        this->unload();
}

bool deepfw::launcher::detail::library::is_loaded() const noexcept
{
    return this->handle_ != nullptr;
}

void deepfw::launcher::detail::library::swap(deepfw::launcher::detail::library &other) noexcept
{
    using std::swap;

    swap(this->handle_, other.handle_);
    swap(this->name_, other.name_);
}

bool deepfw::launcher::detail::library::load(deepfw::core::result_status &) noexcept
{
    if(this->is_loaded())
        return false;

    void * const h = ::dlopen(this->name_.data(), RTLD_NOW | RTLD_LOCAL);

    if(h == nullptr) {
        /* FIXME: set error (from system) */
        return false;
    }

    this->handle_ = h;

    return true;
}

void deepfw::launcher::detail::library::unload() noexcept
{
    if(this->is_loaded()) {
        ::dlclose(this->handle_);
        this->handle_ = nullptr;
    }
}

deepfw::launcher::detail::library &deepfw::launcher::detail::library::operator=(deepfw::launcher::detail::library &&other) noexcept
{
    deepfw::launcher::detail::library tmp{std::move(other)};
    this->swap(tmp);
    return *this;
}

void *deepfw::launcher::detail::library::resolve_impl(const std::string &name) const noexcept
{
    if(!this->is_loaded())
        return nullptr;

    void * const sym = ::dlsym(this->handle_, name.data());

    if(sym == nullptr)
        return nullptr;

    return sym;
}
