#include "deep/posix/user_p.hpp"

deep::posix::user::user()
{
    deep::core::pimpl::construct_on(this);
}

deep::posix::user::user(const user &other)
    : user()
{
    auto &other_d = deep::core::pimpl::get(&other);
    auto &d = deep::core::pimpl::get(this);
    d = other_d;
}

deep::posix::user::user(user &&other) noexcept
    : user()
{
    auto &d = deep::core::pimpl::get(this);
    auto &other_d = deep::core::pimpl::get(&other);
    d = other_d;
}

deep::posix::user::~user()
{
    deep::core::pimpl::destruct_on(this);
}

void deep::posix::user::swap(user &other)
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::posix::user &deep::posix::user::operator=(const deep::posix::user &other)
{
    user(other).swap(*this);
    return *this;
}

deep::posix::user &deep::posix::user::operator=(const deep::posix::user &&other) noexcept
{
    user(std::move(other)).swap(*this);
    return *this;
}

bool deep::posix::user::operator==(const user &other) noexcept
{
    auto &d = deep::core::pimpl::get(this);
    auto &other_d = deep::core::pimpl::get(&other);

    return d == other_d;
}

bool deep::posix::user::operator!=(const user &other) noexcept
{
    return !(*this == other);
}
