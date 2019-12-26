#include "deep/json/document.hpp"
#include "deep/json/detail/load.hpp"
#include "deep/json/detail/save.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::document::pimpl_allocator_type
{
    using private_type = deep::json::value;

    constexpr static auto &get_storage(deep::json::document *doc) noexcept {
        return doc->impl_;
    }

    constexpr static const auto &get_storage(const deep::json::document *doc) noexcept {
        return doc->impl_;
    }
};

deep::json::document::document() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::document *>())))
{
    deep::core::pimpl::construct_on(this);
}

deep::json::document::document(deep::json::document &&other) noexcept
    : document()
{
    this->swap(other);
}

deep::json::document::document(const deep::json::document &other)
    : document()
{
    deep::core::pimpl::get(this) = deep::core::pimpl::get(&other);
}

deep::json::document::document(deep::json::value &&v)
    : document()
{
    this->set_value(std::move(v));
}

deep::json::document::document(const deep::json::value &v)
    : document()
{
    this->set_value(v);
}

deep::json::document::~document()
{
    deep::core::pimpl::destruct_on(this);
}

void deep::json::document::swap(deep::json::document &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::json::value deep::json::document::get_value() const
{
    return deep::core::pimpl::get(this);
}

void deep::json::document::set_value(deep::json::value &&v)
{
    deep::core::pimpl::get(this) = std::move(v);
}

void deep::json::document::set_value(const deep::json::value &v)
{
    deep::core::pimpl::get(this) = v;
}

deep::json::document &deep::json::document::operator=(deep::json::document &&other) noexcept
{
    deep::json::document(std::move(other)).swap(*this);
    return *this;
}

deep::json::document &deep::json::document::operator=(const deep::json::document &other)
{
    deep::json::document(other).swap(*this);
    return *this;
}

/* static */ deep::json::document deep::json::document::load(const deep::core::byte_array &data, deep::core::result::stack &rs)
{
    return deep::json::detail::load_document(data, rs);
}

/* static */ deep::core::byte_array deep::json::document::save(const deep::json::document &doc, deep::core::result::stack &rs)
{
    return deep::json::detail::save_document(doc, rs);
}
