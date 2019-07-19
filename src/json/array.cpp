#include "deep/json/array.hpp"
#include "deep/json/value.hpp"
#include "deep/json/detail/array_impl.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::array_iterator::impl
{
    constexpr explicit impl(deep::json::value *p) noexcept
        : ptr_(p)
    {
    }

    deep::json::value *ptr_;
};

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::array_const_iterator::impl
{
    constexpr explicit impl(const deep::json::value *p) noexcept
        : ptr_(p)
    {
    }

    const deep::json::value *ptr_;
};

deep::json::array::array() noexcept = default;
deep::json::array::array(deep::json::array &&) noexcept = default;

deep::json::array::array(const deep::json::array &other)
    : array()
{
    if(other.impl_ != nullptr)
        this->impl_.emplace(*other.impl_);
}

deep::json::array::~array() = default;

void deep::json::array::swap(deep::json::array &other) noexcept
{
    using std::swap;

    swap(this->impl_, other.impl_);
}

bool deep::json::array::empty() const noexcept
{
    return this->impl_ == nullptr || this->impl_->get_vector_ref().empty();
}

std::size_t deep::json::array::size() const noexcept
{
    if(this->impl_ == nullptr)
        return 0;

    return this->impl_->get_vector_ref().size();
}

deep::json::array::iterator deep::json::array::begin() noexcept
{
    deep::json::array::iterator it;

    if(!this->empty())
        it.impl_->ptr_ = this->impl_->get_vector_ref().data();

    return it;
}

deep::json::array::const_iterator deep::json::array::begin() const noexcept
{
    return this->cbegin();
}

deep::json::array::const_iterator deep::json::array::cbegin() const noexcept
{
    deep::json::array::const_iterator it;

    if(!this->empty())
        it.impl_->ptr_ = this->impl_->get_vector_ref().data();

    return it;
}

deep::json::array::iterator deep::json::array::end() noexcept
{
    deep::json::array::iterator it;

    if(!this->empty())
        it.impl_->ptr_ = this->impl_->get_vector_ref().data() + this->size();

    return it;
}

deep::json::array::const_iterator deep::json::array::end() const noexcept
{
    return this->cend();
}

deep::json::array::const_iterator deep::json::array::cend() const noexcept
{
    deep::json::array::const_iterator it;

    if(!this->empty())
        it.impl_->ptr_ = this->impl_->get_vector_ref().data() + this->size();

    return it;
}

deep::json::array::reverse_iterator deep::json::array::rbegin() noexcept
{
    return deep::json::array::reverse_iterator(this->end());
}

deep::json::array::const_reverse_iterator deep::json::array::rbegin() const noexcept
{
    return this->crbegin();
}

deep::json::array::const_reverse_iterator deep::json::array::crbegin() const noexcept
{
    return deep::json::array::const_reverse_iterator(this->cend());
}

deep::json::array::reverse_iterator deep::json::array::rend() noexcept
{
    return deep::json::array::reverse_iterator(this->begin());
}

deep::json::array::const_reverse_iterator deep::json::array::rend() const noexcept
{
    return this->crend();
}

deep::json::array::const_reverse_iterator deep::json::array::crend() const noexcept
{
    return deep::json::array::const_reverse_iterator(this->cbegin());
}

void deep::json::array::push_back(deep::json::value &&val)
{
    if(this->impl_ == nullptr)
        this->impl_.emplace();

    this->impl_->get_vector_ref().push_back(std::move(val));
}

void deep::json::array::push_back(const deep::json::value &val)
{
    if(this->impl_ == nullptr)
        this->impl_.emplace();

    this->impl_->get_vector_ref().push_back(val);
}

deep::json::value &deep::json::array::operator[](std::size_t index)
{
    return this->impl_->get_vector_ref()[index];
}

const deep::json::value &deep::json::array::operator[](std::size_t index) const
{
    return this->impl_->get_vector_ref()[index];
}

deep::json::array &deep::json::array::operator=(deep::json::array &&) noexcept = default;

deep::json::array &deep::json::array::operator=(const deep::json::array &other)
{
    deep::json::array tmp(other);
    this->swap(tmp);
    return *this;
}

/*** iterator ***/
deep::json::array_iterator::array_iterator() noexcept
    : impl_(deep::core::in_place_t{}, nullptr)
{
}

deep::json::array_iterator::array_iterator(deep::json::array_iterator &&other) noexcept
    : impl_(deep::core::in_place_t{}, std::move(*other.impl_.get()))
{
}

deep::json::array_iterator::array_iterator(const deep::json::array_iterator &other) noexcept
    : impl_(deep::core::in_place_t{}, *other.impl_.get())
{
}

deep::json::array_iterator::~array_iterator() noexcept = default;

deep::json::array_iterator::const_reference deep::json::array_iterator::operator*() const
{
    return *this->impl_->ptr_;
}

deep::json::array_iterator::reference deep::json::array_iterator::operator*()
{
    return *this->impl_->ptr_;
}

deep::json::array_iterator::const_pointer deep::json::array_iterator::operator->() const
{
    return this->impl_->ptr_;
}

deep::json::array_iterator::pointer deep::json::array_iterator::operator->()
{
    return this->impl_->ptr_;
}

deep::json::array_iterator &deep::json::array_iterator::operator++()
{
    ++this->impl_->ptr_;
    return *this;
}

deep::json::array_iterator &deep::json::array_iterator::operator--()
{
    --this->impl_->ptr_;
    return *this;
}

deep::json::array_iterator deep::json::array_iterator::operator++(int)
{
    deep::json::array_iterator it(*this);
    ++(*this);
    return it;
}

deep::json::array_iterator deep::json::array_iterator::operator--(int)
{
    deep::json::array_iterator it(*this);
    --(*this);
    return it;
}

bool deep::json::array_iterator::operator==(const deep::json::array_iterator &other) const noexcept
{
    return this->impl_->ptr_ == other.impl_->ptr_;
}

bool deep::json::array_iterator::operator!=(const deep::json::array_iterator &other) const noexcept
{
    return !(*this == other);
}

deep::json::array_iterator &deep::json::array_iterator::operator=(deep::json::array_iterator &&other) noexcept
{
    *this->impl_ = std::move(*other.impl_);
    return *this;
}

deep::json::array_iterator &deep::json::array_iterator::operator=(const deep::json::array_iterator &other) noexcept
{
    *this->impl_ = *other.impl_;
    return *this;
}

/*** const_iterator ***/
deep::json::array_const_iterator::array_const_iterator() noexcept
    : impl_(deep::core::in_place_t{}, nullptr)
{
}

deep::json::array_const_iterator::array_const_iterator(deep::json::array_const_iterator &&other) noexcept
    : impl_(deep::core::in_place_t{}, std::move(*other.impl_.get()))
{
}

deep::json::array_const_iterator::array_const_iterator(const deep::json::array_const_iterator &other) noexcept
    : impl_(deep::core::in_place_t{}, *other.impl_.get())
{
}

deep::json::array_const_iterator::array_const_iterator(const deep::json::array_iterator &other) noexcept
    : impl_(deep::core::in_place_t{}, other.operator->())
{
}

deep::json::array_const_iterator::~array_const_iterator() noexcept = default;

deep::json::array_const_iterator::const_reference deep::json::array_const_iterator::operator*() const
{
    return *this->impl_->ptr_;
}

deep::json::array_const_iterator::const_pointer deep::json::array_const_iterator::operator->() const
{
    return this->impl_->ptr_;
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator++()
{
    ++this->impl_->ptr_;
    return *this;
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator--()
{
    --this->impl_->ptr_;
    return *this;
}

deep::json::array_const_iterator deep::json::array_const_iterator::operator++(int)
{
    deep::json::array_const_iterator it(*this);
    ++(*this);
    return it;
}

deep::json::array_const_iterator deep::json::array_const_iterator::operator--(int)
{
    deep::json::array_const_iterator it(*this);
    --(*this);
    return it;
}

bool deep::json::array_const_iterator::operator==(const deep::json::array_const_iterator &other) const noexcept
{
    return this->impl_->ptr_ == other.impl_->ptr_;
}

bool deep::json::array_const_iterator::operator!=(const deep::json::array_const_iterator &other) const noexcept
{
    return !(*this == other);
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator=(deep::json::array_const_iterator &&other) noexcept
{
    *this->impl_ = std::move(*other.impl_);
    return *this;
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator=(const deep::json::array_const_iterator &other) noexcept
{
    *this->impl_ = *other.impl_;
    return *this;
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator=(const deep::json::array_iterator &other) noexcept
{
    this->impl_->ptr_ = other.operator->();
    return *this;
}
