#include "deep/json/member.hpp"
#include "deep/json/value.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::member::data
{
    std::string name_;
    deep::json::value value_;
};

deep::json::member::member(const std::string &name)
{
    this->impl_->name_ = name;
    this->impl_->value_ = deep::json::null();
}

deep::json::member::member(deep::json::member &&) = default;
deep::json::member::member(const deep::json::member &) = default;
deep::json::member::~member() = default;

deep::json::member::member(const std::string &name, const deep::json::value &val)
{
    this->impl_->name_ = name;
    this->impl_->value_ = val;
}

std::string deep::json::member::get_name() const
{
    return this->impl_->name_;
}

void deep::json::member::set_name(const std::string &name)
{
    this->impl_->name_ = name;
}

deep::json::value deep::json::member::get_value() const
{
    return this->impl_->value_;
}

void deep::json::member::set_value(const deep::json::value &value)
{
    this->impl_->value_ = value;
}

deep::json::member& deep::json::member::operator=(const deep::json::member &other) = default;
deep::json::member& deep::json::member::operator=(deep::json::member &&other) = default;
