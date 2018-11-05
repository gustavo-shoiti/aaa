#include "deep/launcher/curl/functions.hpp"
#include "deep/launcher/curl/detail/functions_impl.hpp"

deep::launcher::curl::functions::functions() = default;
deep::launcher::curl::functions::~functions() = default;

void *deep::launcher::curl::functions::get_function_pointer(const std::string &name) const noexcept
{
    auto it = this->impl_->map_.find(name);

    if(it != this->impl_->map_.end())
        return it->second;

    return nullptr;
}
