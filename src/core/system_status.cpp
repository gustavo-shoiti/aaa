#include "deep/core/system_status.hpp"

#include "deep/core/show_message_and_exit.hpp"

#include <cstring>

namespace {

deep::core::system_status::flags_type private_get_flag_mask(deep::core::system_status::flag f)
{
    switch (f) {
    case deep::core::system_status::flag::system_error:    return 0x1;
    case deep::core::system_status::flag::bug:             return 0x2;
    }

    deep::core::show_message_and_exit(1, "BUG FOUND! Valor inválido para o tipo deep::core::system_status::flag: %s:%d", __FILE__, __LINE__);
}

}

deep::core::system_status::system_status()
    : identifier_(nullptr),
      category_(0),
      flags_(0),
      code_(0),
      system_error_(0)
{
}

deep::core::system_status::system_status(const system_status &other)
    : identifier_(other.identifier_),
      category_(other.category_),
      flags_(other.flags_),
      code_(other.code_),
      system_error_(other.system_error_)
{
}

deep::core::system_status::~system_status()
{
}

deep::core::system_status &deep::core::system_status::operator=(const system_status &other)
{
    this->assign(other);
    return *this;
}

void deep::core::system_status::assign(const system_status &ss)
{
    this->identifier_ = ss.identifier_;
    this->category_ = ss.category_;
    this->flags_ = ss.flags_;
    this->code_ = ss.code_;
    this->system_error_ = ss.system_error_;
}

void deep::core::system_status::reset()
{
    this->identifier_ = nullptr;
    this->category_ = 0;
    this->flags_ = 0;
    this->code_ = 0;
    this->system_error_ = 0;
}

bool deep::core::system_status::has_error() const
{
    return this->identifier_ != nullptr;
}

deep::core::system_status::category_type deep::core::system_status::get_category() const
{
    return this->category_;
}

deep::core::system_status::flags_type deep::core::system_status::get_flags() const
{
    return this->flags_;
}

deep::core::system_status::code_type deep::core::system_status::get_code() const
{
    return this->code_;
}

deep::core::system_status::system_error_type deep::core::system_status::get_system_error_code() const
{
    return this->system_error_;
}

const char * deep::core::system_status::get_system_error_message() const
{
    return std::strerror(this->system_error_);
}

bool deep::core::system_status::has_system_error_flag() const
{
    return this->flags_ & private_get_flag_mask(flag::system_error);
}

bool deep::core::system_status::has_bug_flag() const
{
    return this->flags_ & private_get_flag_mask(flag::bug);
}

void deep::core::system_status::assign_impl(category_type category,
                                            code_type code,
                                            system_error_type system_error)
{
    this->category_ = category;
    this->flags_ = 0;
    this->code_ = code;
    this->system_error_ = system_error;

    if (this->system_error_ != 0)
        this->flags_ |= private_get_flag_mask(flag::system_error);
}
