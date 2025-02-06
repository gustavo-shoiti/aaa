#include "deep/core/byte_array.hpp"
#include "deep/core/math.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/detail/byte_array_data.hpp"

#include <limits>
#include <memory>
#include <cstdlib>
#include <cstring>

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::byte_array::impl_data {
    deep::core::detail::byte_array_data *ptr_;
};

deep::core::byte_array::byte_array() noexcept
    : impl_(deep::core::in_place_t(), deep::core::byte_array::impl_data{deep::core::detail::byte_array_impl::allocate_empty()})
{
}

deep::core::byte_array::byte_array(deep::core::byte_array::size_type count)
    : byte_array(count, 0)
{
}

deep::core::byte_array::byte_array(deep::core::byte_array::size_type count, deep::core::byte_array::byte_type value)
    : byte_array()
{
    this->assign(count, value);
}

deep::core::byte_array::byte_array(std::initializer_list<unsigned char> ilist)
    : byte_array(ilist.begin(), ilist.end())
{
}

deep::core::byte_array::byte_array(const char *str)
    : byte_array()
{
    this->assign(str);
}

deep::core::byte_array::byte_array(deep::core::byte_array &&other) noexcept
    : byte_array()
{
    this->swap(other);
}

deep::core::byte_array::byte_array(const deep::core::byte_array &other)
    : impl_(deep::core::in_place_t(), deep::core::byte_array::impl_data{deep::core::detail::byte_array_impl::allocate_copy(other.impl_->ptr_)})
{
}

deep::core::byte_array::~byte_array()
{
    deep::core::detail::byte_array_impl::deallocate(this->impl_->ptr_);
}

deep::core::byte_array::iterator deep::core::byte_array::begin() noexcept
{
    return deep::core::byte_array::iterator{this->data()};
}

deep::core::byte_array::const_iterator deep::core::byte_array::begin() const noexcept
{
    return this->cbegin();
}

deep::core::byte_array::const_iterator deep::core::byte_array::cbegin() const noexcept
{
    return deep::core::byte_array::const_iterator{this->data()};
}

deep::core::byte_array::iterator deep::core::byte_array::end() noexcept
{
    return deep::core::byte_array::iterator{this->data() + this->size()};
}

deep::core::byte_array::const_iterator deep::core::byte_array::end() const noexcept
{
    return this->cend();
}

deep::core::byte_array::const_iterator deep::core::byte_array::cend() const noexcept
{
    return deep::core::byte_array::const_iterator{this->data() + this->size()};
}

deep::core::byte_array::reverse_iterator deep::core::byte_array::rbegin() noexcept
{
    return deep::core::byte_array::reverse_iterator{this->end()};
}

deep::core::byte_array::const_reverse_iterator deep::core::byte_array::rbegin() const noexcept
{
    return deep::core::byte_array::const_reverse_iterator{this->end()};
}

deep::core::byte_array::const_reverse_iterator deep::core::byte_array::crbegin() const noexcept
{
    return deep::core::byte_array::const_reverse_iterator{this->cend()};
}

deep::core::byte_array::reverse_iterator deep::core::byte_array::rend() noexcept
{
    return deep::core::byte_array::reverse_iterator{this->begin()};
}

deep::core::byte_array::const_reverse_iterator deep::core::byte_array::rend() const noexcept
{
    return deep::core::byte_array::const_reverse_iterator{this->begin()};
}

deep::core::byte_array::const_reverse_iterator deep::core::byte_array::crend() const noexcept
{
    return deep::core::byte_array::const_reverse_iterator{this->cbegin()};
}

void deep::core::byte_array::assign(deep::core::byte_array::size_type count, deep::core::byte_array::byte_type value)
{
    deep::core::detail::byte_array_impl::resize(this->impl_->ptr_, count);
    deep::core::detail::byte_array_impl::fill(this->impl_->ptr_, value);
}

void deep::core::byte_array::assign(const deep::core::byte_array &ba)
{
    this->assign(ba.begin(), ba.end());
}

void deep::core::byte_array::assign(std::initializer_list<unsigned char> ilist)
{
    this->assign(ilist.begin(), ilist.end());
}

deep::core::byte_array &deep::core::byte_array::append(deep::core::byte_array::size_type count, deep::core::byte_array::byte_type value)
{
    this->insert(this->end(), count, value);
    return *this;
}

deep::core::byte_array &deep::core::byte_array::append(const deep::core::byte_array &ba)
{
    this->insert(this->end(), ba);
    return *this;
}

deep::core::byte_array &deep::core::byte_array::append(std::initializer_list<unsigned char> ilist)
{
    this->insert(this->end(), ilist);
    return *this;
}

deep::core::byte_array::reference deep::core::byte_array::at(deep::core::byte_array::size_type pos)
{
    deep::core::detail::byte_array_impl::check_range(this->impl_->ptr_, pos);
    return this->impl_->ptr_->get_data()[pos];
}

deep::core::byte_array::const_reference deep::core::byte_array::at(deep::core::byte_array::size_type pos) const
{
    deep::core::detail::byte_array_impl::check_range(this->impl_->ptr_, pos);
    return this->impl_->ptr_->get_data()[pos];
}

deep::core::byte_array::pointer deep::core::byte_array::data() noexcept
{
    return this->impl_->ptr_->get_data();
}

deep::core::byte_array::const_pointer deep::core::byte_array::data() const noexcept
{
    return this->impl_->ptr_->get_data();
}

deep::core::byte_array::reference deep::core::byte_array::front()
{
    return *this->begin();
}

deep::core::byte_array::const_reference deep::core::byte_array::front() const
{
    return *this->begin();
}

deep::core::byte_array::reference deep::core::byte_array::back()
{
    return *(this->end() - 1);
}

deep::core::byte_array::const_reference deep::core::byte_array::back() const
{
    return *(this->end() - 1);
}

void deep::core::byte_array::clear() noexcept
{
    deep::core::detail::byte_array_impl::resize(this->impl_->ptr_, 0);
}

void deep::core::byte_array::reserve(deep::core::byte_array::size_type new_capacity)
{
    deep::core::detail::byte_array_impl::reallocate(this->impl_->ptr_, new_capacity);
}

deep::core::byte_array::iterator deep::core::byte_array::insert(deep::core::byte_array::const_iterator pos, deep::core::byte_array::byte_type value)
{
    return this->insert(pos, 1, value);
}

deep::core::byte_array::iterator deep::core::byte_array::insert(deep::core::byte_array::const_iterator pos,
                                                                deep::core::byte_array::size_type count,
                                                                deep::core::byte_array::byte_type value)
{
    return deep::core::byte_array::iterator{deep::core::detail::byte_array_impl::insert(this->impl_->ptr_, std::addressof(*pos), count, value)};
}

deep::core::byte_array::iterator deep::core::byte_array::insert(deep::core::byte_array::const_iterator pos, const deep::core::byte_array &ba)
{
    return this->insert(pos, ba.begin(), ba.end());
}

deep::core::byte_array::iterator deep::core::byte_array::insert(deep::core::byte_array::const_iterator pos, std::initializer_list<unsigned char> ilist)
{
    return this->insert(pos, ilist.begin(), ilist.end());
}

deep::core::byte_array::iterator deep::core::byte_array::erase(deep::core::byte_array::const_iterator pos)
{
    return this->erase(pos, pos + 1);
}

deep::core::byte_array::iterator deep::core::byte_array::erase(deep::core::byte_array::const_iterator first, deep::core::byte_array::const_iterator last)
{
    return deep::core::byte_array::iterator{deep::core::detail::byte_array_impl::erase(this->impl_->ptr_, std::addressof(*first), std::addressof(*last))};
}

void deep::core::byte_array::push_back(deep::core::byte_array::byte_type value)
{
    this->insert(this->end(), value);
}

void deep::core::byte_array::pop_back()
{
    this->erase(this->end() - 1);
}

void deep::core::byte_array::resize(deep::core::byte_array::size_type count)
{
    this->resize(count, 0);
}

void deep::core::byte_array::resize(deep::core::byte_array::size_type count, deep::core::byte_array::byte_type value)
{
    if(count > this->impl_->ptr_->size_)
        this->insert(this->end(), count - this->impl_->ptr_->size_, value);
    else
        deep::core::detail::byte_array_impl::resize(this->impl_->ptr_, count);
}

void deep::core::byte_array::swap(deep::core::byte_array &other) noexcept
{
    using std::swap;
    swap(this->impl_->ptr_, other.impl_->ptr_);
}

bool deep::core::byte_array::empty() const noexcept
{
    return this->size() == 0;
}

deep::core::byte_array::size_type deep::core::byte_array::size() const noexcept
{
    return this->impl_->ptr_->size_;
}

deep::core::byte_array::size_type deep::core::byte_array::max_size() const noexcept
{
    return deep::core::detail::byte_array_impl::get_maximum_size(this->impl_->ptr_);
}

deep::core::byte_array::size_type deep::core::byte_array::capacity() const noexcept
{
    return this->impl_->ptr_->allocated_;
}

deep::core::byte_array &deep::core::byte_array::operator=(deep::core::byte_array &&other) noexcept
{
    deep::core::byte_array tmp{std::move(other)};
    this->swap(tmp);
    return *this;
}

deep::core::byte_array &deep::core::byte_array::operator=(const deep::core::byte_array &other)
{
    this->assign(other.begin(), other.end());
    return *this;
}

deep::core::byte_array &deep::core::byte_array::operator=(const char *str)
{
    this->assign(str);
    return *this;
}

deep::core::byte_array &deep::core::byte_array::operator=(std::initializer_list<unsigned char> ilist)
{
    this->assign(ilist.begin(), ilist.end());
    return *this;
}

bool deep::core::byte_array::operator==(const deep::core::byte_array &other) const noexcept
{
    return this->size() == other.size() && std::memcmp(this->data(), other.data(), this->size()) == 0;
}

deep::core::byte_array::reference deep::core::byte_array::operator[](deep::core::byte_array::size_type pos)
{
    return this->data()[pos];
}

deep::core::byte_array::const_reference deep::core::byte_array::operator[](deep::core::byte_array::size_type pos) const
{
    return this->data()[pos];
}

void deep::core::byte_array::assign(const char *str)
{
    this->assign(str, std::strlen(str));
}

void deep::core::byte_array::assign(const char *str, std::size_t size)
{
    this->assign(str, str + size);
}

void deep::core::byte_array::assign(const char *first, const char *last)
{
    this->assign(reinterpret_cast<deep::core::byte_array::const_pointer>(first),
                 reinterpret_cast<deep::core::byte_array::const_pointer>(last));
}

void deep::core::byte_array::assign(deep::core::byte_array::const_pointer first, deep::core::byte_array::const_pointer last)
{
    const auto new_size = deep::core::adjust_integral<deep::core::byte_array::size_type>(last - first);

    deep::core::detail::byte_array_impl::resize(this->impl_->ptr_, new_size);
    deep::core::detail::byte_array_impl::copy(this->impl_->ptr_, first, last);
}

deep::core::byte_array &deep::core::byte_array::append(const char *str)
{
    this->insert(this->end(), str);
    return *this;
}

deep::core::byte_array &deep::core::byte_array::append(const char *str, std::size_t size)
{
    this->insert(this->end(), str, size);
    return *this;
}

deep::core::byte_array &deep::core::byte_array::append(const char *first, const char *last)
{
    this->insert(this->end(), first, last);
    return *this;
}

deep::core::byte_array &deep::core::byte_array::append(deep::core::byte_array::const_pointer first, deep::core::byte_array::const_pointer last)
{
    this->insert(this->end(), first, last);
    return *this;
}

deep::core::byte_array::iterator deep::core::byte_array::insert(deep::core::byte_array::const_iterator pos, const char *str)
{
    return this->insert(pos, str, std::strlen(str));
}

deep::core::byte_array::iterator deep::core::byte_array::insert(deep::core::byte_array::const_iterator pos, const char *str, std::size_t size)
{
    return this->insert(pos, str, str + size);
}

deep::core::byte_array::iterator deep::core::byte_array::insert(deep::core::byte_array::const_iterator pos, const char *first, const char *last)
{
    return this->insert(pos,
                        reinterpret_cast<deep::core::byte_array::const_pointer>(first),
                        reinterpret_cast<deep::core::byte_array::const_pointer>(last));
}

deep::core::byte_array::iterator deep::core::byte_array::insert(deep::core::byte_array::const_iterator pos,
                                                                       deep::core::byte_array::const_pointer first,
                                                                       deep::core::byte_array::const_pointer last)
{
    return deep::core::byte_array::iterator{deep::core::detail::byte_array_impl::insert(this->impl_->ptr_, std::addressof(*pos), first, last)};
}

bool deep::core::byte_array::starts_with(const deep::core::byte_array &other) const noexcept
{
    return this->size() >= other.size() && std::memcmp(other.data(), this->data(), other.size()) == 0;
}

bool deep::core::byte_array::starts_with(deep::core::byte_array::byte_type value) const noexcept
{
    return this->starts_with(deep::core::byte_array(1, value));
}

bool deep::core::byte_array::starts_with(const deep::core::byte_array::byte_type *value) const
{
    return this->starts_with(deep::core::byte_array(reinterpret_cast<const char *>(value)));
}

bool deep::core::byte_array::ends_with(const deep::core::byte_array &other) const noexcept
{
    return this->size() >= other.size() && std::memcmp(other.data(), this->data() + this->size() - other.size(), other.size()) == 0;
}

bool deep::core::byte_array::ends_with(deep::core::byte_array::byte_type value) const noexcept
{
    return this->ends_with(deep::core::byte_array(1, value));
}

bool deep::core::byte_array::ends_with(const deep::core::byte_array::byte_type *value) const
{
    return this->ends_with(deep::core::byte_array(reinterpret_cast<const char *>(value)));
}
