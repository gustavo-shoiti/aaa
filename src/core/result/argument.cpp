#include "deep/core/result/argument.hpp"
#include "deep/core/static_storage.hpp"

#include <new>
#include <memory>
#include <cstring>

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::result::detail::argument_data
{
    const char * name_;
    const char * value_;
};

namespace {

deep::core::static_storage<deep::core::result::detail::argument_data, 64> static_argument_data;

deep::core::result::detail::argument_data * construct_static_argument_data() noexcept
{
    static const char * static_argument_name_ = "out-of-memory";
    static const char * static_argument_value_ = "Não foi poossível alocar memoria para um result status argument";

    deep::core::result::detail::argument_data * argument = static_argument_data.construct();
    if(argument == nullptr)
        deep::core::show_message_and_exit("Não foi possível obter memoria estática para construir um argument_data", 1);

    argument->name_ = static_argument_name_;
    argument->value_ = static_argument_value_;

    return argument;
}

deep::core::result::detail::argument_data * construct_argument_data(const char * name, const char * value) noexcept
{
    std::size_t size_of_name = (name == nullptr) ? 0 : std::strlen(name) + 1;
    auto unique_name = std::unique_ptr<char[]>(new (std::nothrow) char[size_of_name]);
    if(unique_name == nullptr)
        return construct_static_argument_data();

    std::size_t size_of_value = (value == nullptr) ? 0 : std::strlen(value) + 1;
    auto unique_value = std::unique_ptr<char[]>(new (std::nothrow) char[size_of_value]);
    if(unique_value == nullptr)
        return construct_static_argument_data();

    deep::core::result::detail::argument_data * argument = new (std::nothrow) deep::core::result::detail::argument_data;
    if(argument == nullptr)
        return construct_static_argument_data();

    std::strncpy(unique_name.get(), name, size_of_name);
    std::strncpy(unique_value.get(), value, size_of_value);

    argument->name_ = unique_name.release();
    argument->value_ = unique_value.release();

    return argument;
}

void destruct_argument_data(deep::core::result::detail::argument_data * argument) noexcept
{
    if(static_argument_data.contains(argument)) {
        static_argument_data.destruct(argument);
    } else {
        delete[] argument->name_;
        delete[] argument->value_;
        delete argument;
    }
}

}

deep::core::result::argument::argument(argument &&other) noexcept
    : impl_(other.impl_)
{
    other.impl_ = nullptr;
}

deep::core::result::argument::argument(const argument &other) noexcept
    : impl_(nullptr)
{
    if(other.impl_ != nullptr)
        this->impl_ = construct_argument_data(other.impl_->name_, other.impl_->value_);
}

deep::core::result::argument &deep::core::result::argument::operator=(argument &&other) noexcept
{
    if(this->impl_ != nullptr)
        destruct_argument_data(this->impl_);

    this->impl_ = other.impl_;
    other.impl_ = nullptr;
    return *this;
}

deep::core::result::argument &deep::core::result::argument::operator=(const deep::core::result::argument &other) noexcept
{
    if(this->impl_ != nullptr)
        destruct_argument_data(this->impl_);

    deep::core::result::argument tmp(other);
    *this = std::move(tmp);
    return *this;
}

deep::core::result::argument::argument(const char * name, const char * value) noexcept
    : impl_(construct_argument_data(name, value))
{
}

deep::core::result::argument::~argument()
{
    if(this->impl_ != nullptr) {
        destruct_argument_data(this->impl_);
        this->impl_ = nullptr;
    }
}

const char * deep::core::result::argument::get_name() const noexcept
{
    if(this->impl_ != nullptr)
        return this->impl_->name_;

    return nullptr;
}

const char * deep::core::result::argument::get_value() const noexcept
{
    if(this->impl_ != nullptr)
        return this->impl_->value_;

    return "";
}
