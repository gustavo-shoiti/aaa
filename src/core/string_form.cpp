#include "deep/core/string_form.hpp"

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::string_buffer<std::string>::dados
{
    std::string str_;
    std::string *ptr_;
};

deep::core::string_buffer<std::string>::string_buffer()
{
    this->impl_->ptr_ = &this->impl_->str_;
}

deep::core::string_buffer<std::string>::string_buffer(std::string *str)
{
    this->impl_->ptr_ = str;
}

deep::core::string_buffer<std::string>::~string_buffer() = default;

char *deep::core::string_buffer<std::string>::prepare(std::size_t size)
{
    this->impl_->ptr_->resize(size);

    return this->data();
}

char *deep::core::string_buffer<std::string>::commit(std::size_t size)
{
    this->impl_->ptr_->resize(size);

    return this->data();
}

std::string deep::core::string_buffer<std::string>::get_string() const
{
    return *this->impl_->ptr_;
}

char *deep::core::string_buffer<std::string>::data()
{
#if __cplusplus >= 201703L
    return this->impl_->ptr_.data();
#else
    return std::addressof(this->impl_->ptr_->operator[](0));
#endif
}

std::size_t deep::core::string_buffer<std::string>::size()
{
    return this->impl_->ptr_->size();
}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::const_string_buffer<std::string>::dados
{
    const std::string *ptr_;
};

deep::core::const_string_buffer<std::string>::const_string_buffer(const std::string *str)
{
    this->impl_->ptr_ = str;
}

deep::core::const_string_buffer<std::string>::~const_string_buffer() = default;

const char *deep::core::const_string_buffer<std::string>::data() const
{
    return this->impl_->ptr_->data();
}

std::size_t deep::core::const_string_buffer<std::string>::size() const
{
    return this->impl_->ptr_->size();
}
