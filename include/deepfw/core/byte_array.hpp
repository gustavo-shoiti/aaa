#ifndef __DEEPFW_CORE_BYTE_ARRAY_HPP_INCLUDED
#define __DEEPFW_CORE_BYTE_ARRAY_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/detail/iterator.hpp"
#include "deepfw/core/pimpl.hpp"

#include <vector>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY byte_array /* TODO: adicionar suporte a Allocator */
{
    DEEPFW_DECLARE_PIMPL(byte_array)

    /*
    * No padrão do C++ está definido que o retorno do sizeof() é a quantidade de bytes
    * do tipo informado no parâmetro e que o valor retornado para os tipos char, unsigned char
    * e signed char deve ser sempre 1 (§ 5.3.3/1). Isso leva a entender que, independente
    * do número de bits que compoem o byte (ver macro CHAR_BIT), o tamanho dos tipos
    * char, unsigned char e signed char serão sempre 1 byte.
    */
    typedef unsigned char byte_type;

    template <typename T>
    using require_input_iterator = typename std::enable_if_t<
                                                std::is_base_of<
                                                    std::input_iterator_tag,
                                                    typename std::iterator_traits<T>::iterator_category
                                                >::value,
                                                T
                                            >;

public:
    using size_type              = std::size_t;
    using value_type             = byte_type;
    using difference_type        = std::ptrdiff_t;
    using reference              = value_type &;
    using const_reference        = const value_type &;
    using pointer                = value_type *;
    using const_pointer          = const value_type *;
    using iterator               = deepfw::core::detail::iterator_wrapper<pointer>;
    using const_iterator         = deepfw::core::detail::iterator_wrapper<const_pointer>;
    using reverse_iterator       = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    byte_array() noexcept;
    byte_array(size_type count);
    byte_array(size_type count, byte_type value);
    byte_array(std::initializer_list<unsigned char> ilist);
    byte_array(byte_array &&other) noexcept;
    byte_array(const byte_array &other);
    ~byte_array();

    template <typename InputIterator, typename = byte_array::require_input_iterator<InputIterator>>
    byte_array(InputIterator first, InputIterator last) : byte_array{}
    {
        this->assign(first, last);
    }

    template <std::size_t N>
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

    template <typename InputIterator, typename = byte_array::require_input_iterator<InputIterator>>
    void assign(InputIterator first, InputIterator last) {
        this->assign_it(deepfw::core::detail::unwrap_iterator(first), deepfw::core::detail::unwrap_iterator(last));
    }

    template <std::size_t N>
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

    template <typename InputIterator, typename = byte_array::require_input_iterator<InputIterator>>
    iterator insert(const_iterator pos, InputIterator first, InputIterator last) {
        return this->insert_it(pos, deepfw::core::detail::unwrap_iterator(first), deepfw::core::detail::unwrap_iterator(last));
    }

    template <std::size_t N>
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
    byte_array &operator=(const char (&str)[N]) {
        this->assign(str);
        return *this;
    }

    reference operator[](size_type pos);
    const_reference operator[](size_type pos) const;

private:
    template <typename InputIterator>
    void assign_it(InputIterator first, InputIterator last) {
        this->clear();

        while(first != last) {
            this->push_back(*first);
            first++;
        }
    }

    template <typename InputIterator>
    iterator insert_it(const_iterator pos, InputIterator first, InputIterator last) {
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

    void assign_it(const char *first, const char *last);
    void assign_it(const_pointer first, const_pointer last);
    iterator insert_it(const_iterator pos, const char *first, const char *last);
    iterator insert_it(const_iterator pos, const_pointer first, const_pointer last);
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_BYTE_ARRAY_HPP_INCLUDED */
