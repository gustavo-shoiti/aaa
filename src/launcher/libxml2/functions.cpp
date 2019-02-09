#include "deep/launcher/libxml2/functions.hpp"
#include "deep/launcher/libxml2/detail/functions_impl.hpp"

deep::launcher::libxml2::functions::functions() = default;
deep::launcher::libxml2::functions::~functions() = default;

void deep::launcher::libxml2::functions::run_xml_free_function(void *mem) const noexcept
{
    (*this->impl_->free_func_ptr_)(mem);
}

void deep::launcher::libxml2::functions::run_set_init_generic_error_func(xmlGenericErrorFunc *f) const noexcept
{
    (*this->impl_->init_generic_error_default_func_ptr_)(f);
}

void *deep::launcher::libxml2::functions::get_function_pointer(const std::string &name) const noexcept
{
    auto it = this->impl_->map_.find(name);

    if(it != this->impl_->map_.end())
        return it->second;

    return nullptr;
}
