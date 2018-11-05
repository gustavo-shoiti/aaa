#ifndef DEEP_CORE_BYTE_ARRAY_HPP_INCLUDE
#define DEEP_CORE_BYTE_ARRAY_HPP_INCLUDE

#include "deep/core/config.hpp"
#include "deep/core/pimpl.hpp"

#include <vector>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

namespace detail {
namespace byte_array_impl {
struct data;
} /* byte_array_impl */
} /* detail */

class DEEPBASE_CORE_VISIBILITY_CLASS byte_array
{
    /*
    * No padrão do C++ está definido que o retorno do sizeof() é a quantidade de bytes
    * do tipo informado no parâmetro e que o valor retornado para os tipos char, unsigned char
    * e signed char deve ser sempre 1 (§ 5.3.3/1). Isso leva a entender que, independente
    * do número de bits que compoem o byte (ver macro CHAR_BIT), o tamanho dos tipos
    * char, unsigned char e signed char serão sempre 1 byte.
    */
    typedef unsigned char byte_type;

    // testar  SFINAE-friendly
    template <typename T> struct is_input_iterator : std::integral_constant<bool, std::is_base_of<std::input_iterator_tag, typename std::iterator_traits<T>::iterator_category>::value> {};

public:
    using size_type              = std::size_t;
    using value_type             = byte_type;
    using difference_type        = std::ptrdiff_t;
    using reference              = value_type &;
    using const_reference        = const value_type &;
    using pointer                = value_type *;
    using const_pointer          = const value_type *;
    using iterator               = pointer;
    using const_iterator         = const_pointer;
    using reverse_iterator       = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    byte_array() noexcept;
    byte_array(size_type count);
    byte_array(size_type count, byte_type value);
    byte_array(std::initializer_list<unsigned char> ilist);
    byte_array(byte_array &&other) noexcept;
    byte_array(const byte_array &other);
    ~byte_array();

    template <typename InputIterator, std::enable_if_t<is_input_iterator<InputIterator>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_TEMPLATEMETHODIMPLICITINSTANCIATION
    byte_array(InputIterator first, InputIterator last) : byte_array{}
    {
        this->assign(first, last);
    }

    template <std::size_t N>
    DEEPBASE_CORE_VISIBILITY_TEMPLATEMETHODIMPLICITINSTANCIATION
    byte_array(const char (&str)[N]) : byte_array{str, str + N - 1}
    {
    }

    iterator begin() noexcept;
    const_iterator begin() const noexcept;
    const_iterator cbegin() const noexcept;

    iterator end() noexcept;
    const_iterator end() const noexcept;
    const_iterator cend() const noexcept;

    reverse_iterator rbegin() noexcept;
    const_reverse_iterator rbegin() const noexcept;
    const_reverse_iterator crbegin() const noexcept;

    reverse_iterator rend() noexcept;
    const_reverse_iterator rend() const noexcept;
    const_reverse_iterator crend() const noexcept;

    void assign(size_type count, byte_type value);
    void assign(std::initializer_list<unsigned char> ilist);

    template <typename InputIterator, std::enable_if_t<is_input_iterator<InputIterator>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_TEMPLATEMETHODIMPLICITINSTANCIATION
    void assign(InputIterator first, InputIterator last) {
        this->clear();

        while(first != last) {
            this->push_back(*first);
            first++;
        }
    }

    template <std::size_t N>
    DEEPBASE_CORE_VISIBILITY_TEMPLATEMETHODIMPLICITINSTANCIATION
    void assign(const char (&str)[N]) {
        this->assign(str, str + N - 1);
    }

    reference at(size_type pos);
    const_reference at(size_type pos) const;

    pointer data() noexcept;
    const_pointer data() const noexcept;

    reference front();
    const_reference front() const;

    reference back();
    const_reference back() const;

    void clear() noexcept;
    void reserve(size_type new_capacity);
    iterator insert(const_iterator pos, byte_type value);
    iterator insert(const_iterator pos, size_type count, byte_type value);
    iterator insert(const_iterator pos, std::initializer_list<unsigned char> ilist);

    template <typename InputIterator, std::enable_if_t<is_input_iterator<InputIterator>::value, int> = 0>
    DEEPBASE_CORE_VISIBILITY_TEMPLATEMETHODIMPLICITINSTANCIATION
    iterator insert(const_iterator pos, InputIterator first, InputIterator last) {
        iterator ret;

        if(first != last) {
            ret = this->insert(pos, *first);

            first++;
            iterator new_pos = ret;

            while(first != last) {
                new_pos = this->insert(++new_pos, *first);
                first++;
            }
        } else {
            ret = this->begin() + std::distance(this->cbegin(), pos);
        }

        return ret;
    }

    template <std::size_t N>
    DEEPBASE_CORE_VISIBILITY_TEMPLATEMETHODIMPLICITINSTANCIATION
    iterator insert(const_iterator pos, const char (&str)[N]) {
        return this->insert(pos, str, str + N - 1);
    }

    iterator erase(const_iterator pos);
    iterator erase(const_iterator first, const_iterator last);
    void push_back(byte_type value);
    void pop_back();
    void resize(size_type count);
    void resize(size_type count, byte_type value);
    void swap(byte_array &other) noexcept;

    bool empty() const noexcept;
    size_type size() const noexcept;
    size_type max_size() const noexcept;
    size_type capacity() const noexcept;

    byte_array &operator=(byte_array &&other) noexcept;
    byte_array &operator=(const byte_array &other);
    byte_array &operator=(std::initializer_list<unsigned char> ilist);

    template <std::size_t N>
    DEEPBASE_CORE_VISIBILITY_TEMPLATEMETHODIMPLICITINSTANCIATION
    byte_array &operator=(const char (&str)[N]) {
        this->assign(str);
        return *this;
    }

    reference operator[](size_type pos);
    const_reference operator[](size_type pos) const;

    void assign(const char *first, const char *last);
    void assign(const_pointer first, const_pointer last);
    iterator insert(const_iterator pos, const char *first, const char *last);
    iterator insert(const_iterator pos, const_pointer first, const_pointer last);
private:
    deep::core::pimpl::container<deep::core::detail::byte_array_impl::data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_BYTE_ARRAY_HPP_INCLUDE */
