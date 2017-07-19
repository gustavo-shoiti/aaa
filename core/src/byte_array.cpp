#include "deepfw/core/byte_array.hpp"

deepfw::core::byte_array::byte_array()
{
}

deepfw::core::byte_array::byte_array(deepfw::core::byte_array::size_type count)
    : vector_(count, deepfw::core::byte_array::byte_type())
{
}

deepfw::core::byte_array::byte_array(deepfw::core::byte_array::size_type count, deepfw::core::byte_array::byte_type value)
    : vector_(count, value)
{
}

deepfw::core::byte_array::byte_array(const deepfw::core::byte_array &other)
    : vector_(other.vector_)
{
}

deepfw::core::byte_array::~byte_array()
{
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::begin()
{
    return this->vector_.begin();
}

deepfw::core::byte_array::const_iterator deepfw::core::byte_array::begin() const
{
    return this->vector_.begin();
}

deepfw::core::byte_array::const_iterator deepfw::core::byte_array::cbegin() const
{
    return this->vector_.cbegin();
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::end()
{
    return this->vector_.end();
}

deepfw::core::byte_array::const_iterator deepfw::core::byte_array::end() const
{
    return this->vector_.end();
}

deepfw::core::byte_array::const_iterator deepfw::core::byte_array::cend() const
{
    return this->vector_.cend();
}

deepfw::core::byte_array::reverse_iterator deepfw::core::byte_array::rbegin()
{
    return this->vector_.rbegin();
}

deepfw::core::byte_array::const_reverse_iterator deepfw::core::byte_array::rbegin() const
{
    return this->vector_.rbegin();
}

deepfw::core::byte_array::const_reverse_iterator deepfw::core::byte_array::crbegin() const
{
    return this->vector_.crbegin();
}

deepfw::core::byte_array::reverse_iterator deepfw::core::byte_array::rend()
{
    return this->vector_.rend();
}

deepfw::core::byte_array::const_reverse_iterator deepfw::core::byte_array::rend() const
{
    return this->vector_.rend();
}

deepfw::core::byte_array::const_reverse_iterator deepfw::core::byte_array::crend() const
{
    return this->vector_.crend();
}

void deepfw::core::byte_array::assign(deepfw::core::byte_array::size_type count, deepfw::core::byte_array::byte_type value)
{
    this->vector_.assign(count, value);
}

deepfw::core::byte_array::reference deepfw::core::byte_array::at(deepfw::core::byte_array::size_type pos)
{
    return this->vector_.at(pos);
}

deepfw::core::byte_array::const_reference deepfw::core::byte_array::at(deepfw::core::byte_array::size_type pos) const
{
    return this->vector_.at(pos);
}

deepfw::core::byte_array::pointer deepfw::core::byte_array::data()
{
    return this->vector_.data();
}

deepfw::core::byte_array::const_pointer deepfw::core::byte_array::data() const
{
    return this->vector_.data();
}

deepfw::core::byte_array::reference deepfw::core::byte_array::front()
{
    return this->vector_.front();
}

deepfw::core::byte_array::const_reference deepfw::core::byte_array::front() const
{
    return this->vector_.front();
}

deepfw::core::byte_array::reference deepfw::core::byte_array::back()
{
    return this->vector_.back();
}

deepfw::core::byte_array::const_reference deepfw::core::byte_array::back() const
{
    return this->vector_.back();
}

void deepfw::core::byte_array::clear()
{
    this->vector_.clear();
}

void deepfw::core::byte_array::reserve(deepfw::core::byte_array::size_type new_capacity)
{
    this->vector_.reserve(new_capacity);
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::insert(deepfw::core::byte_array::const_iterator pos, deepfw::core::byte_array::byte_type value)
{
    return this->vector_.insert(pos, value);
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::insert(deepfw::core::byte_array::const_iterator pos, deepfw::core::byte_array::size_type count,
                                                                    deepfw::core::byte_array::byte_type value)
{
    return this->vector_.insert(pos, count, value);
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::erase(deepfw::core::byte_array::const_iterator pos)
{
    return this->vector_.erase(pos);
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::erase(deepfw::core::byte_array::const_iterator first, deepfw::core::byte_array::const_iterator last)
{
    return this->vector_.erase(first, last);
}

void deepfw::core::byte_array::push_back(deepfw::core::byte_array::byte_type value)
{
    this->vector_.push_back(value);
}

void deepfw::core::byte_array::pop_back()
{
    this->vector_.pop_back();
}

void deepfw::core::byte_array::resize(deepfw::core::byte_array::size_type count)
{
    this->vector_.resize(count);
}

void deepfw::core::byte_array::resize(deepfw::core::byte_array::size_type count, deepfw::core::byte_array::byte_type value)
{
    this->vector_.resize(count, value);
}

void deepfw::core::byte_array::swap(deepfw::core::byte_array &other)
{
    this->vector_.swap(other.vector_);
}

bool deepfw::core::byte_array::empty() const
{
    return this->vector_.empty();
}

deepfw::core::byte_array::size_type deepfw::core::byte_array::size() const
{
    return this->vector_.size();
}

deepfw::core::byte_array::size_type deepfw::core::byte_array::max_size() const
{
    return this->vector_.max_size();
}

deepfw::core::byte_array::size_type deepfw::core::byte_array::capacity() const
{
    return this->vector_.capacity();
}

deepfw::core::byte_array &deepfw::core::byte_array::operator=(const deepfw::core::byte_array &other)
{
    this->vector_ = other.vector_;
    return *this;
}

deepfw::core::byte_array::reference deepfw::core::byte_array::operator[](deepfw::core::byte_array::size_type pos)
{
    return this->vector_[pos];
}

deepfw::core::byte_array::const_reference deepfw::core::byte_array::operator[](deepfw::core::byte_array::size_type pos) const
{
    return this->vector_[pos];
}
