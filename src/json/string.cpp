#include "deep/json/string.hpp"
#include "deep/json/detail/string_impl.hpp"

#include <cstring>
#include <algorithm>

namespace {

int deepjson_compare_strings(const char *str1, std::size_t len1, const char *str2, std::size_t len2) noexcept
{
    const int r = std::strncmp(str1, str2, std::min(len1, len2));

    if(r != 0)
        return r;

    if(len1 < len2)
        return -1;
    else if(len1 > len2)
        return 1;

    return 0;
}

}

deep::json::string::string() noexcept = default;
deep::json::string::string(deep::json::string &&) noexcept = default;

deep::json::string::string(const deep::json::string &other)
    : string()
{
    if(other.impl_ != nullptr)
        this->impl_.emplace(*other.impl_);
}

deep::json::string::string(deep::core::string_view sv)
    : impl_(deep::core::in_place_t{}, sv)
{
}

deep::json::string::~string() = default;

void deep::json::string::swap(deep::json::string &other) noexcept
{
    using std::swap;

    swap(this->impl_, other.impl_);
}

const char *deep::json::string::data() const noexcept
{
    if(this->impl_ == nullptr)
        return "";

    return this->impl_->get_string_ref().data();
}

std::size_t deep::json::string::length() const noexcept
{
    if(this->impl_ == nullptr)
        return 0;

    return this->impl_->get_string_ref().length();
}

std::string deep::json::string::to_std_string() const
{
    if(this->impl_ == nullptr)
        return {};

    return this->impl_->get_string_ref();
}

int deep::json::string::compare(const deep::json::string &other) const noexcept
{
    return deepjson_compare_strings(this->data(), this->length(), other.data(), other.length());
}

int deep::json::string::compare(deep::core::string_view sv) const noexcept
{
    return deepjson_compare_strings(this->data(), this->length(), sv.data(), sv.length());
}

deep::json::string &deep::json::string::operator=(deep::json::string &&) noexcept = default;

deep::json::string &deep::json::string::operator=(const deep::json::string &other)
{
    deep::json::string tmp(other);
    this->swap(tmp);
    return *this;
}
