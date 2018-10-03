#include "deep/json/boolean.hpp"
#include "rapidjson/document.h"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::boolean::data
{
    bool bool_;
};

deep::json::boolean::boolean() = default;
deep::json::boolean::boolean(deep::json::boolean &&) noexcept = default;
deep::json::boolean::boolean(const deep::json::boolean &) = default;
deep::json::boolean::~boolean() = default;

void deep::json::boolean::set_bool(bool value)
{
    this->impl_->bool_ = value;
}

bool deep::json::boolean::get_bool() const noexcept
{
    return this->impl_->bool_;
}

/* explicit */ deep::json::boolean::operator bool()
{
    return this->impl_->bool_;
}

bool deep::json::boolean::operator==(const deep::json::boolean &other)
{
    return (this->impl_->bool_ == other.impl_->bool_);
}

bool deep::json::boolean::operator!=(const deep::json::boolean &other)
{
    return !(*this == other);
}

deep::json::boolean& deep::json::boolean::operator=(const deep::json::boolean &other) = default;
deep::json::boolean& deep::json::boolean::operator=(deep::json::boolean &&other) = default;
