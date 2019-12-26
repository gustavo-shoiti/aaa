#include "deep/json/string.hpp"
#include "deep/json/detail/string_data.hpp"

deep::json::string::string() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::string *>(), nullptr)))
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::json::string::string(deep::json::string &&other) noexcept
    : string()
{
    this->swap(other);
}

deep::json::string::string(const deep::json::string &other)
    : string()
{
    this->assign(other.get_data(), other.get_length());
}

deep::json::string::~string()
{
    {
        auto &d = deep::core::pimpl::get(this);

        if(d != nullptr) {
            delete d.get();
            d = nullptr;
        }
    }

    deep::core::pimpl::destruct_on(this);
}

const char *deep::json::string::get_data() const noexcept
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        return "";

    return d->str_.data();
}

std::size_t deep::json::string::get_length() const noexcept
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        return 0;

    return d->str_.length();
}

bool deep::json::string::is_empty() const noexcept
{
    return this->get_length() == 0;
}

int deep::json::string::compare(const deep::json::string &other) const noexcept
{
    if(this->get_length() < other.get_length())
        return -1;
    else if(this->get_length() > other.get_length())
        return 1;

    return std::memcmp(this->get_data(), other.get_data(), this->get_length());
}

void deep::json::string::swap(deep::json::string &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

void deep::json::string::assign(const char *str, std::size_t len)
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        d = new deep::json::detail::string_data;

    d->str_.assign(str, len);
}

deep::json::string &deep::json::string::operator=(deep::json::string &&other) noexcept
{
    deep::json::string(std::move(other)).swap(*this);
    return *this;
}

deep::json::string &deep::json::string::operator=(const deep::json::string &other)
{
    deep::json::string(other).swap(*this);
    return *this;
}
