#include "deep/json/document.hpp"
#include "deep/json/status_code.hpp"
#include "deep/json/detail/load.hpp"
#include "deep/json/detail/save.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::document::data
{
    data(deep::json::value &&v) noexcept : value_(std::move(v)) {}
    data(const deep::json::value &v) : value_(v) {}

    deep::json::value value_;
};

deep::json::document::document() noexcept = default;
deep::json::document::document(deep::json::document &&) noexcept = default;

deep::json::document::document(const deep::json::document &other)
    : document()
{
    if(other.impl_ != nullptr)
        this->impl_.emplace(*other.impl_);
}

deep::json::document::document(deep::json::value &&v)
    : impl_(deep::core::in_place_t{}, std::move(v))
{
}

deep::json::document::document(const deep::json::value &v)
    : impl_(deep::core::in_place_t{}, v)
{
}

deep::json::document::~document() = default;

void deep::json::document::swap(deep::json::document &other) noexcept
{
    using std::swap;

    swap(this->impl_, other.impl_);
}

deep::json::value deep::json::document::get_value() const
{
    return this->impl_->value_;
}

void deep::json::document::set_value(const deep::json::value &value)
{
    this->impl_->value_ = value;
}

/* static */ deep::json::document deep::json::document::load(const deep::core::byte_array &data, deep::core::result::stack &rs)
{
    return deep::json::detail::load_document(data, rs);
}

/* static */ deep::core::byte_array deep::json::document::save(const deep::json::document &doc, deep::core::result::stack &rs)
{
    return deep::json::detail::save_document(doc, rs);
}

deep::json::document &deep::json::document::operator=(deep::json::document &&) noexcept = default;

deep::json::document &deep::json::document::operator=(const deep::json::document &other)
{
    deep::json::document tmp(other);
    this->swap(tmp);
    return *this;
}

deep::json::document &deep::json::document::operator=(deep::json::value &&v)
{
    deep::json::document tmp(std::move(v));
    this->swap(tmp);
    return *this;
}

deep::json::document &deep::json::document::operator=(const deep::json::value &v)
{
    deep::json::document tmp(v);
    this->swap(tmp);
    return *this;
}
