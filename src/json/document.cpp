#include "deep/json/document.hpp"
#include "deep/json/status_code.hpp"

#include "deep/json/detail/load.hpp"
#include "deep/json/detail/save.hpp"

#include "deep/core/variant.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::document::data
{
    deep::json::value value_;
};

deep::json::document::document()
{
}

deep::json::document::document(deep::json::document &&) = default;
deep::json::document::document(const deep::json::document &) = default;
deep::json::document::~document() = default;

deep::json::document::document(const deep::json::value &value)
{
    this->impl_->value_ = value;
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

deep::json::document& deep::json::document::operator=(const deep::json::document &other) = default;
deep::json::document& deep::json::document::operator=(deep::json::document &&other) = default;
