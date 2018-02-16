#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/math.hpp"
#include "deepfw/core/adjust_integral.hpp"

#include <limits>
#include <memory>
#include <cstdlib>
#include <string>

namespace {

struct byte_array_data
{
    byte_array_data() = delete;
    byte_array_data(byte_array_data &&) = delete;
    byte_array_data(const byte_array_data &) = delete;

    byte_array_data &operator=(byte_array_data &&) = delete;
    byte_array_data &operator=(const byte_array_data &) = delete;

    deepfw::core::byte_array::size_type size_;
    deepfw::core::byte_array::size_type allocated_;
    deepfw::core::byte_array::size_type data_offset_;

    unsigned char *get_data() noexcept {
        return reinterpret_cast<unsigned char *>(this) + this->data_offset_;
    }

    const unsigned char *get_data() const noexcept {
        return reinterpret_cast<const unsigned char *>(this) + this->data_offset_;
    }
};

class byte_array_impl
{
public:
    static byte_array_data *allocate_empty() noexcept /*__attribute__((warn_unused_result))*/ {
        return byte_array_impl::get_shared_empty();
    }

    static byte_array_data *allocate_copy(const byte_array_data *other) /*__attribute__((warn_unused_result))*/ {
        byte_array_data *ptr = byte_array_impl::allocate(other->size_);

        if(other->size_ > 0) {
            ptr->size_ = other->size_;
            byte_array_impl::copy_impl(ptr->get_data(), other->get_data(), other->get_data() + other->size_);
        }

        return ptr;
    }

    static void deallocate(byte_array_data *ptr) noexcept {
        if(ptr != byte_array_impl::get_shared_empty())
            std::free(ptr);
    }

    static void reallocate(byte_array_data *&ptr, deepfw::core::byte_array::size_type size) {
        if(ptr == byte_array_impl::get_shared_empty()) {
            ptr = byte_array_impl::allocate(size);
            return;
        }

        deepfw::core::byte_array::size_type header_size = 0;

        const auto block_size = byte_array_impl::calculate_block_size(size, &header_size);

        if(block_size < 1)
            throw std::length_error{"byte_array_impl::reallocate"};

        /*
        * Enquanto não estiver considerando alinhamento não faz sentido que o 'header_size'
        * seja diferente durante as chamadas do byte_array_impl::calculate_block_size
        */
        if(ptr->data_offset_ != header_size)
            throw std::logic_error{"[deepfw]: internal error: ptr->data_offset_ != header_size"};

        if(ptr->allocated_ >= (block_size - header_size))
            return;

        byte_array_data *new_ptr = reinterpret_cast<byte_array_data *>(std::realloc(ptr, block_size));

        if(new_ptr == nullptr)
            throw std::bad_alloc{};

        new_ptr->allocated_ = block_size - header_size;

        ptr = new_ptr;
    }

    static void resize(byte_array_data *&ptr, deepfw::core::byte_array::size_type size) {
        byte_array_impl::reallocate(ptr, size);

        if(ptr != byte_array_impl::get_shared_empty())
            ptr->size_ = size;
    }

    static void grow(byte_array_data *&ptr, deepfw::core::byte_array::size_type increment) {
        deepfw::core::byte_array::size_type new_size = 0;

        if(deepfw::core::add_overflow(&new_size, ptr->size_, increment))
            throw std::length_error{"byte_array_impl::grow"};

        byte_array_impl::resize(ptr, new_size);
    }

    static void fill(byte_array_data *ptr, unsigned char value) {
        if(ptr != byte_array_impl::get_shared_empty())
            byte_array_impl::fill_impl(ptr->get_data(), ptr->get_data() + ptr->size_, value);
    }

    static unsigned char *insert(byte_array_data *&ptr, const unsigned char *pos, deepfw::core::byte_array::size_type count, unsigned char value) {
        const auto index = pos - ptr->get_data();

        if(count >= 1) {
            const auto old_size = ptr->size_;

            byte_array_impl::grow(ptr, count);
            byte_array_impl::copy_backward_impl(ptr->get_data() + ptr->size_, ptr->get_data() + index, ptr->get_data() + old_size);
            byte_array_impl::fill_impl(ptr->get_data() + index, ptr->get_data() + index + count, value);
        }

        return ptr->get_data() + index;
    }

    static unsigned char *insert(byte_array_data *&ptr, const unsigned char *pos, const unsigned char *first, const unsigned char *last) {
        const auto index = pos - ptr->get_data();

        if(first != last) {
            const auto count = deepfw::core::adjust_integral<deepfw::core::byte_array::size_type>(last - first);
            const auto old_size = ptr->size_;

            byte_array_impl::grow(ptr, count);
            byte_array_impl::copy_backward_impl(ptr->get_data() + ptr->size_, ptr->get_data() + index, ptr->get_data() + old_size);
            byte_array_impl::copy_impl(ptr->get_data() + index, first, last);
        }

        return ptr->get_data() + index;
    }

    static unsigned char *erase(byte_array_data *ptr, const unsigned char *first, const unsigned char *last) {
        const auto first_index = first - ptr->get_data();

        if(first != last) {
            const auto last_index = last - ptr->get_data();

            byte_array_impl::copy_impl(ptr->get_data() + first_index, ptr->get_data() + last_index, ptr->get_data() + ptr->size_);

            ptr->size_ -= deepfw::core::adjust_integral<deepfw::core::byte_array::size_type>(last_index - first_index);
        }

        return ptr->get_data() + first_index;
    }

    static unsigned char *copy(byte_array_data *ptr, const unsigned char *first, const unsigned char *last) {
        return byte_array_impl::copy_impl(ptr->get_data(), first, last);
    }

    static deepfw::core::byte_array::size_type get_maximum_size(const byte_array_data *ptr) noexcept {
        return byte_array_impl::get_maximum_size_impl(ptr->data_offset_);
    }

    static void check_range(const byte_array_data *ptr, deepfw::core::byte_array::size_type index) {
        if(index >= ptr->size_) {
            std::string str = "The index ";

            str += std::to_string(index);
            str += " is not within the range of byte array (size: ";
            str += std::to_string(ptr->size_);
            str += ")";

            throw std::out_of_range{str};
        }
    }

private:
    static byte_array_data *get_shared_empty() noexcept {
        static byte_array_data static_data{0, 0, sizeof(byte_array_data)};
        return &static_data;
    }

    static deepfw::core::byte_array::size_type get_maximum_size_impl(deepfw::core::byte_array::size_type header_size) noexcept {
        return std::numeric_limits<deepfw::core::byte_array::size_type>::max() - header_size;
    }

    /*
    * Até 1024 bytes, sempre dobra o tamanho até que seja suficiente para armazenar 'required_size' bytes.
    * Após 1024 bytes, sempre retorna o proxímo multiplo de 1024.
    */
    static deepfw::core::byte_array::size_type calculate_block_size(deepfw::core::byte_array::size_type required_size, deepfw::core::byte_array::size_type *header_size) noexcept {
        constexpr deepfw::core::byte_array::size_type PAGE_SIZE = 1024;  /* Precisa ser sempre o resultado de uma potencia na base 2! (sério, essa função inteira se baseia nisso) */
        constexpr deepfw::core::byte_array::size_type PAGE_MASK = PAGE_SIZE - 1;
        constexpr deepfw::core::byte_array::size_type HEADER_SIZE = sizeof(byte_array_data);

        if(required_size > byte_array_impl::get_maximum_size_impl(HEADER_SIZE))
            return 0;

        deepfw::core::byte_array::size_type block_size = 0;

        if(deepfw::core::add_overflow(&block_size, required_size, HEADER_SIZE))
            return 0;

        if(block_size < PAGE_SIZE) {
            block_size = deepfw::core::next_power_of_2(block_size);
        } else if(block_size & PAGE_MASK) {
            deepfw::core::byte_array::size_type new_block_size = 0;

            if(!deepfw::core::add_overflow(&new_block_size, block_size, (PAGE_MASK - (block_size & PAGE_MASK)) + 1))
                block_size = new_block_size;
        }

        *header_size = HEADER_SIZE;

        return block_size;
    }

    static byte_array_data *allocate(deepfw::core::byte_array::size_type size) {
        if(size < 1)
            return byte_array_impl::allocate_empty();

        deepfw::core::byte_array::size_type header_size = 0;

        const auto block_size = byte_array_impl::calculate_block_size(size, &header_size);

        if(block_size < 1)
            throw std::length_error{"byte_array_impl::allocate"};

        byte_array_data *ptr = reinterpret_cast<byte_array_data *>(std::malloc(block_size));

        if(ptr == nullptr)
            throw std::bad_alloc{};

        ptr->size_ = 0;
        ptr->allocated_ = block_size - header_size;
        ptr->data_offset_ = header_size;

        return ptr;
    }

    static unsigned char *copy_impl(unsigned char *dest, const unsigned char *begin, const unsigned char *end) {
        while(begin != end) {
            *dest = *begin;

            dest++;
            begin++;
        }

        return dest;
    }

    static void copy_backward_impl(unsigned char *dest, const unsigned char *begin, const unsigned char *end) {
        while(begin != end)
            *(--dest) = *(--end);
    }

    static void fill_impl(unsigned char *begin, unsigned char *end, unsigned char value) {
        while(begin != end) {
            *begin = value;
            begin++;
        }
    }
};

}

DEEPFW_DEFINE_PIMPL(deepfw::core::byte_array, byte_array_data *)

deepfw::core::byte_array::byte_array() noexcept(noexcept(deepfw::core::pimpl::construct_data(static_cast<deepfw::core::byte_array *>(nullptr), byte_array_impl::allocate_empty())))
{
    deepfw::core::pimpl::construct_data(this, byte_array_impl::allocate_empty());
}

deepfw::core::byte_array::byte_array(deepfw::core::byte_array::size_type count)
    : byte_array(count, 0)
{
}

deepfw::core::byte_array::byte_array(deepfw::core::byte_array::size_type count, deepfw::core::byte_array::byte_type value)
    : byte_array()
{
    this->assign(count, value);
}

deepfw::core::byte_array::byte_array(std::initializer_list<unsigned char> ilist)
    : byte_array(ilist.begin(), ilist.end())
{
}

deepfw::core::byte_array::byte_array(deepfw::core::byte_array &&other) noexcept
    : byte_array()
{
    this->swap(other);
}

deepfw::core::byte_array::byte_array(const deepfw::core::byte_array &other)
{
    deepfw::core::pimpl::construct_data(this, byte_array_impl::allocate_copy(deepfw::core::pimpl::get_data(&other)));
}

deepfw::core::byte_array::~byte_array()
{
    {
        DEEPFW_D(this);
        byte_array_impl::deallocate(d);
    }

    deepfw::core::pimpl::destruct_data(this);
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::begin() noexcept
{
    return deepfw::core::byte_array::iterator{this->data()};
}

deepfw::core::byte_array::const_iterator deepfw::core::byte_array::begin() const noexcept
{
    return this->cbegin();
}

deepfw::core::byte_array::const_iterator deepfw::core::byte_array::cbegin() const noexcept
{
    return deepfw::core::byte_array::const_iterator{this->data()};
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::end() noexcept
{
    return deepfw::core::byte_array::iterator{this->data() + this->size()};
}

deepfw::core::byte_array::const_iterator deepfw::core::byte_array::end() const noexcept
{
    return this->cend();
}

deepfw::core::byte_array::const_iterator deepfw::core::byte_array::cend() const noexcept
{
    return deepfw::core::byte_array::const_iterator{this->data() + this->size()};
}

deepfw::core::byte_array::reverse_iterator deepfw::core::byte_array::rbegin() noexcept
{
    return deepfw::core::byte_array::reverse_iterator{this->end()};
}

deepfw::core::byte_array::const_reverse_iterator deepfw::core::byte_array::rbegin() const noexcept
{
    return deepfw::core::byte_array::const_reverse_iterator{this->end()};
}

deepfw::core::byte_array::const_reverse_iterator deepfw::core::byte_array::crbegin() const noexcept
{
    return deepfw::core::byte_array::const_reverse_iterator{this->cend()};
}

deepfw::core::byte_array::reverse_iterator deepfw::core::byte_array::rend() noexcept
{
    return deepfw::core::byte_array::reverse_iterator{this->begin()};
}

deepfw::core::byte_array::const_reverse_iterator deepfw::core::byte_array::rend() const noexcept
{
    return deepfw::core::byte_array::const_reverse_iterator{this->begin()};
}

deepfw::core::byte_array::const_reverse_iterator deepfw::core::byte_array::crend() const noexcept
{
    return deepfw::core::byte_array::const_reverse_iterator{this->cbegin()};
}

void deepfw::core::byte_array::assign(deepfw::core::byte_array::size_type count, deepfw::core::byte_array::byte_type value)
{
    DEEPFW_D(this);

    byte_array_impl::resize(d, count);
    byte_array_impl::fill(d, value);
}

void deepfw::core::byte_array::assign(std::initializer_list<unsigned char> ilist)
{
    this->assign(ilist.begin(), ilist.end());
}

deepfw::core::byte_array::reference deepfw::core::byte_array::at(deepfw::core::byte_array::size_type pos)
{
    DEEPFW_D(this);

    byte_array_impl::check_range(d, pos);

    return d->get_data()[pos];
}

deepfw::core::byte_array::const_reference deepfw::core::byte_array::at(deepfw::core::byte_array::size_type pos) const
{
    DEEPFW_D(this);

    byte_array_impl::check_range(d, pos);

    return d->get_data()[pos];
}

deepfw::core::byte_array::pointer deepfw::core::byte_array::data() noexcept
{
    DEEPFW_D(this);
    return d->get_data();
}

deepfw::core::byte_array::const_pointer deepfw::core::byte_array::data() const noexcept
{
    DEEPFW_D(this);
    return d->get_data();
}

deepfw::core::byte_array::reference deepfw::core::byte_array::front()
{
    return *this->begin();
}

deepfw::core::byte_array::const_reference deepfw::core::byte_array::front() const
{
    return *this->begin();
}

deepfw::core::byte_array::reference deepfw::core::byte_array::back()
{
    return *(this->end() - 1);
}

deepfw::core::byte_array::const_reference deepfw::core::byte_array::back() const
{
    return *(this->end() - 1);
}

void deepfw::core::byte_array::clear() noexcept
{
    DEEPFW_D(this);

    byte_array_impl::resize(d, 0);
}

void deepfw::core::byte_array::reserve(deepfw::core::byte_array::size_type new_capacity)
{
    DEEPFW_D(this);

    byte_array_impl::reallocate(d, new_capacity);
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::insert(deepfw::core::byte_array::const_iterator pos, deepfw::core::byte_array::byte_type value)
{
    return this->insert(pos, 1, value);
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::insert(deepfw::core::byte_array::const_iterator pos,
                                                                    deepfw::core::byte_array::size_type count,
                                                                    deepfw::core::byte_array::byte_type value)
{
    DEEPFW_D(this);

    return deepfw::core::byte_array::iterator{byte_array_impl::insert(d, std::addressof(*pos), count, value)};
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::insert(deepfw::core::byte_array::const_iterator pos, std::initializer_list<unsigned char> ilist)
{
    return this->insert(pos, ilist.begin(), ilist.end());
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::erase(deepfw::core::byte_array::const_iterator pos)
{
    return this->erase(pos, pos + 1);
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::erase(deepfw::core::byte_array::const_iterator first, deepfw::core::byte_array::const_iterator last)
{
    DEEPFW_D(this);

    return deepfw::core::byte_array::iterator{byte_array_impl::erase(d, std::addressof(*first), std::addressof(*last))};
}

void deepfw::core::byte_array::push_back(deepfw::core::byte_array::byte_type value)
{
    this->insert(this->end(), value);
}

void deepfw::core::byte_array::pop_back()
{
    this->erase(this->end() - 1);
}

void deepfw::core::byte_array::resize(deepfw::core::byte_array::size_type count)
{
    this->resize(count, 0);
}

void deepfw::core::byte_array::resize(deepfw::core::byte_array::size_type count, deepfw::core::byte_array::byte_type value)
{
    DEEPFW_D(this);

    if(count > d->size_)
        this->insert(this->end(), count - d->size_, value);
    else
        byte_array_impl::resize(d, count);
}

void deepfw::core::byte_array::swap(deepfw::core::byte_array &other) noexcept
{
    using std::swap;
    swap(deepfw::core::pimpl::get_data(this), deepfw::core::pimpl::get_data(&other));
}

bool deepfw::core::byte_array::empty() const noexcept
{
    return this->size() == 0;
}

deepfw::core::byte_array::size_type deepfw::core::byte_array::size() const noexcept
{
    DEEPFW_D(this);
    return d->size_;
}

deepfw::core::byte_array::size_type deepfw::core::byte_array::max_size() const noexcept
{
    DEEPFW_D(this);
    return byte_array_impl::get_maximum_size(d);
}

deepfw::core::byte_array::size_type deepfw::core::byte_array::capacity() const noexcept
{
    DEEPFW_D(this);
    return d->allocated_;
}

deepfw::core::byte_array &deepfw::core::byte_array::operator=(deepfw::core::byte_array &&other) noexcept
{
    deepfw::core::byte_array tmp{std::move(other)};
    this->swap(tmp);
    return *this;
}

deepfw::core::byte_array &deepfw::core::byte_array::operator=(const deepfw::core::byte_array &other)
{
    this->assign(other.begin(), other.end());
    return *this;
}

deepfw::core::byte_array &deepfw::core::byte_array::operator=(std::initializer_list<unsigned char> ilist)
{
    this->assign(ilist.begin(), ilist.end());
    return *this;
}

deepfw::core::byte_array::reference deepfw::core::byte_array::operator[](deepfw::core::byte_array::size_type pos)
{
    return this->data()[pos];
}

deepfw::core::byte_array::const_reference deepfw::core::byte_array::operator[](deepfw::core::byte_array::size_type pos) const
{
    return this->data()[pos];
}

void deepfw::core::byte_array::assign_it(const char *first, const char *last)
{
    this->assign_it(reinterpret_cast<deepfw::core::byte_array::const_pointer>(first),
                    reinterpret_cast<deepfw::core::byte_array::const_pointer>(last));
}

void deepfw::core::byte_array::assign_it(deepfw::core::byte_array::const_pointer first, deepfw::core::byte_array::const_pointer last)
{
    DEEPFW_D(this);

    const auto new_size = deepfw::core::adjust_integral<deepfw::core::byte_array::size_type>(last - first);

    byte_array_impl::resize(d, new_size);
    byte_array_impl::copy(d, first, last);
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::insert_it(deepfw::core::byte_array::const_iterator pos, const char *first, const char *last)
{
    return this->insert_it(pos,
                           reinterpret_cast<deepfw::core::byte_array::const_pointer>(first),
                           reinterpret_cast<deepfw::core::byte_array::const_pointer>(last));
}

deepfw::core::byte_array::iterator deepfw::core::byte_array::insert_it(deepfw::core::byte_array::const_iterator pos,
                                                                       deepfw::core::byte_array::const_pointer first,
                                                                       deepfw::core::byte_array::const_pointer last)
{
    DEEPFW_D(this);

    return deepfw::core::byte_array::iterator{byte_array_impl::insert(d, std::addressof(*pos), first, last)};
}
