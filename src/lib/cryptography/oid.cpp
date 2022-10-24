#include "deep/cryptography/oid.hpp"


deep::core::string_view deep::cryptography::oid::get_id() const
{
    return this->id_;
}

bool deep::cryptography::oid::operator<(const deep::cryptography::oid &other) const noexcept
{
    return (this->id_ < other.id_);
}

bool deep::cryptography::oid::operator==(const deep::cryptography::oid &other) const noexcept
{
    return (this->id_ == other.id_);
}

bool deep::cryptography::oid::operator!=(const deep::cryptography::oid &other) const noexcept
{
    return !(*this == other);
}
