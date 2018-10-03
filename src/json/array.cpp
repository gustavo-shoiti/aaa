#include "deep/json/array.hpp"
#include "deep/json/value.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::array::data
{
    std::vector<deep::json::value> array_;
};

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::array::iterator::data
{
    data() {}
    data(deep::json::value* it) : it_(it) {}
    deep::json::value* it_;
};

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::array_const_iterator::data
{
    data() {}
    data(const deep::json::value* it) : it_(it) {}
    const deep::json::value* it_;
};

deep::json::array::array() = default;
deep::json::array::array(deep::json::array &&) = default;
deep::json::array::array(const deep::json::array &) = default;
deep::json::array::~array() = default;

void deep::json::array::swap(deep::json::array &other) noexcept
{
    this->impl_->array_.swap(other.impl_->array_);
}

std::size_t deep::json::array::size() const
{
    return this->impl_->array_.size();
}

bool deep::json::array::empty() const
{
    return this->impl_->array_.empty();
}

deep::json::array::iterator deep::json::array::begin() noexcept
{
    return deep::json::array::iterator(this->impl_->array_.data());
}

deep::json::array::iterator deep::json::array::end() noexcept
{
    return deep::json::array::iterator(this->impl_->array_.data() + this->impl_->array_.size());
}

deep::json::array::const_iterator deep::json::array::begin() const noexcept
{
    return this->cbegin();
}

deep::json::array::const_iterator deep::json::array::end() const noexcept
{
    return this->cend();
}

deep::json::array::const_iterator deep::json::array::cbegin() const noexcept
{
    return deep::json::array::const_iterator(this->impl_->array_.data());
}

deep::json::array::const_iterator deep::json::array::cend() const noexcept
{
    return deep::json::array::const_iterator(this->impl_->array_.data() + this->impl_->array_.size());
}

void deep::json::array::push_back(const deep::json::value &val)
{
    this->impl_->array_.push_back(val);
}

deep::json::array::reverse_iterator deep::json::array::rbegin() noexcept
{
    return deep::json::array::reverse_iterator(this->end());
}

deep::json::array::reverse_iterator deep::json::array::rend() noexcept
{
    return deep::json::array::reverse_iterator(this->begin());
}

deep::json::array::const_reverse_iterator deep::json::array::rbegin() const noexcept
{
    return this->crbegin();
}

deep::json::array::const_reverse_iterator deep::json::array::rend() const noexcept
{
    return this->crend();
}

deep::json::array::const_reverse_iterator deep::json::array::crbegin() const noexcept
{
    return deep::json::array::const_reverse_iterator(this->cend());
}

deep::json::array::const_reverse_iterator deep::json::array::crend() const noexcept
{
    return deep::json::array::const_reverse_iterator(this->cbegin());
}

//deep::json::array::iterator deep::json::array::erase(deep::json::array::iterator pos)
//{
//    return deep::json::array::iterator(this->impl_->array_.erase(pos.impl_->it_));
//}

//deep::json::array::iterator deep::json::array::erase(deep::json::array::iterator begin_pos, deep::json::array::iterator end_pos)
//{
//    return deep::json::array::iterator(this->impl_->array_.erase(begin_pos.impl_->it_, end_pos.impl_->it_));
//}

const deep::json::value& deep::json::array::operator[](std::size_t value) const
{
    return this->impl_->array_[value];
}

deep::json::value& deep::json::array::operator[](std::size_t value)
{
    return this->impl_->array_[value];
}

deep::json::array& deep::json::array::operator=(const deep::json::array &other) = default;
deep::json::array& deep::json::array::operator=(deep::json::array &&other) = default;

/*====================== ITERATOR ========================*/

deep::json::array_iterator::array_iterator() /*noexcept*/ = default;

/* explicit */ deep::json::array_iterator::array_iterator(deep::json::array_iterator::data &&value) noexcept
{
    this->impl_->it_ = std::move(value.it_);
}

deep::json::array_iterator::array_iterator(deep::json::array_iterator &&) noexcept = default;
deep::json::array_iterator::array_iterator(const deep::json::array_iterator &) noexcept = default;
deep::json::array_iterator::~array_iterator() noexcept = default;

deep::json::array_iterator &deep::json::array_iterator::operator++()
{
    ++this->impl_->it_;
    return *this;
}

deep::json::array_iterator &deep::json::array_iterator::operator--()
{
    --this->impl_->it_;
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

bool deep::json::array_iterator::operator==(const deep::json::array_iterator &other)
{
    return (this->impl_->it_ == other.impl_->it_);
}

bool deep::json::array_iterator::operator!=(const deep::json::array_iterator &other)
{
    return !(*this == other);
}

deep::json::array_iterator::const_reference deep::json::array_iterator::operator*() const
{
    return *this->impl_->it_;
}

deep::json::array_iterator::reference deep::json::array_iterator::operator*()
{
    return *this->impl_->it_;
}

deep::json::array_iterator::const_pointer deep::json::array_iterator::operator->() const
{
    return this->impl_->it_;
}

deep::json::array_iterator::pointer deep::json::array_iterator::operator->()
{
    return this->impl_->it_;
}

deep::json::array_iterator& deep::json::array_iterator::operator=(const deep::json::array_iterator &other) = default;
deep::json::array_iterator& deep::json::array_iterator::operator=(deep::json::array_iterator &&other) = default;

/*====================== CONST_ITERATOR ========================*/

deep::json::array_const_iterator::array_const_iterator() /*noexcept*/ = default;

/* explicit */ deep::json::array_const_iterator::array_const_iterator(deep::json::array_const_iterator::data &&obj) noexcept
{
    this->impl_->it_ = std::move(obj.it_);
}

deep::json::array_const_iterator::array_const_iterator(deep::json::array_const_iterator &&) noexcept = default;
deep::json::array_const_iterator::array_const_iterator(const deep::json::array_const_iterator &) noexcept = default;
deep::json::array_const_iterator::~array_const_iterator() noexcept = default;

deep::json::array_const_iterator &deep::json::array_const_iterator::operator++()
{
    ++this->impl_->it_;
    return *this;
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator--()
{
    --this->impl_->it_;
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

bool deep::json::array_const_iterator::operator==(const deep::json::array_const_iterator &other)
{
    return (this->impl_->it_ == other.impl_->it_);
}

bool deep::json::array_const_iterator::operator!=(const deep::json::array_const_iterator &other)
{
    return !(*this == other);
}

deep::json::array_const_iterator::reference deep::json::array_const_iterator::operator*() const
{
    return *this->impl_->it_;
}

deep::json::array_const_iterator::pointer deep::json::array_const_iterator::operator->() const
{
    return this->impl_->it_;
}

deep::json::array_const_iterator& deep::json::array_const_iterator::operator=(const deep::json::array_const_iterator &other) = default;
deep::json::array_const_iterator& deep::json::array_const_iterator::operator=(deep::json::array_const_iterator &&other) = default;
