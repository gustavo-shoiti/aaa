#include "deep/launcher/openssl/functions.hpp"
#include "deep/launcher/openssl/detail/functions_impl.hpp"

deep::launcher::openssl::functions::functions() = default;
deep::launcher::openssl::functions::~functions() = default;

void *deep::launcher::openssl::functions::get_function_pointer(const std::string &name) const noexcept
{
    auto it = this->impl_->map_.find(name);

    if(it != this->impl_->map_.end())
        return it->second;

    return nullptr;
}
