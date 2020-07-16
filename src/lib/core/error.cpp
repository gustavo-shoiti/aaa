#include "deep/core/error.hpp"

#include <utility>

//deep::core::base_error_data::base_error_data() noexcept
//{
//}
//
//deep::core::base_error_data::~base_error_data()
//{
//}

deep::core::error::error() noexcept
    : data_(nullptr), handler_(nullptr)
{
}

deep::core::error::error(deep::core::error &&other) noexcept
    : error()
{
    this->swap(other);
}

deep::core::error::error(const deep::core::error &other)
    : error()
{
    if(other.handler_ != nullptr) {
        other.handler_->copy_construct_(this->data_, other.data_);
        this->handler_ = other.handler_;
    }
}

deep::core::error::~error()
{
    if(this->handler_ != nullptr) {
        this->handler_->destruct_(this->data_);
        this->handler_ = nullptr;
    }
}

void deep::core::error::swap(deep::core::error &other) noexcept
{
    using std::swap;

    swap(this->data_, other.data_);
    swap(this->handler_, other.handler_);
}

std::string deep::core::error::get_message() const
{
    if(this->handler_ != nullptr)
        return this->handler_->get_message_(this->data_);

    return {};
}

deep::core::error &deep::core::error::operator=(deep::core::error &&other) noexcept
{
    deep::core::error(std::move(other)).swap(*this);
    return *this;
}

deep::core::error &deep::core::error::operator=(const deep::core::error &other)
{
    deep::core::error(other).swap(*this);
    return *this;
}
