#include "deep/json/string.hpp"

#include "rapidjson/document.h"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::string::data_t
{
    std::string string_;
};

deep::json::string::string() = default;
deep::json::string::string(deep::json::string &&) = default;
deep::json::string::string(const deep::json::string &) = default;

deep::json::string::string(const char* str)
{
    this->impl_->string_ = std::string(str);
}

deep::json::string::string(const std::string &str)
{
    this->impl_->string_ = str;
}

deep::json::string::~string() = default;

const char* deep::json::string::data() const
{
    return this->impl_->string_.c_str();
}

unsigned long int deep::json::string::length() const
{
    return this->impl_->string_.length();
}

//template <std::size_t N>
//bool deep::json::string::operator==(const char (&other)[N])
//{
//    return !(std::strncmp(this->data(), other, N));
//}

//template <std::size_t N>
//bool deep::json::string::operator!=(const char (&other)[N])
//{
//    return (std::strncmp(this->data(), other, N));
//}

bool deep::json::string::operator==(const std::string &other)
{
    return (this->impl_->string_ == other);
}

bool deep::json::string::operator!=(const std::string &other)
{
    return !(*this == other);
}

bool deep::json::string::operator==(const deep::json::string &other)
{
    return (*this == other.impl_->string_);
}

bool deep::json::string::operator!=(const deep::json::string &other)
{
    return !(*this == other);
}

deep::json::string& deep::json::string::operator=(const deep::json::string &other) = default;
deep::json::string& deep::json::string::operator=(deep::json::string &&other) = default;
