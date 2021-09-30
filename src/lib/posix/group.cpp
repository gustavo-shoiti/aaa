#include "deep/posix/group_p.hpp"

deep::posix::group::group()
{
    deep::core::pimpl::construct_on(this);
}

deep::posix::group::group(const group &other)
    : group()
{
    auto &other_d = deep::core::pimpl::get(&other);
    auto &d = deep::core::pimpl::get(this);
    d = other_d;
}

deep::posix::group::group(group &&other) noexcept
    : group()
{
    auto &d = deep::core::pimpl::get(this);
    auto &other_d = deep::core::pimpl::get(&other);
    d = other_d;
}

deep::posix::group::~group()
{
    deep::core::pimpl::destruct_on(this);
}

void deep::posix::group::swap(group &other)
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::posix::group &deep::posix::group::operator=(const deep::posix::group &other)
{
    group(other).swap(*this);
    return *this;
}

deep::posix::group &deep::posix::group::operator=(const deep::posix::group &&other) noexcept
{
    group(std::move(other)).swap(*this);
    return *this;
}

bool deep::posix::group::operator==(const group &other) noexcept
{
    auto &d = deep::core::pimpl::get(this);
    auto &other_d = deep::core::pimpl::get(&other);

    return d == other_d;
}

bool deep::posix::group::operator!=(const group &other) noexcept
{
    return !(*this == other);
}
