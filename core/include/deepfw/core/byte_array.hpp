#ifndef __DEEPFW_CORE_BYTE_ARRAY_HPP_INCLUDED
#define __DEEPFW_CORE_BYTE_ARRAY_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/type_traits.hpp"

#include <vector>

namespace deepfw {
namespace core {

/*
* Esta classe não é simplesmente um typedef para std::vector porque,
* além de implementar algoritimos especializados para manipulação de array
* de bytes, existe a intenção de eliminar as difereças entre C++03 e C++11 como,
* por exemplo, a existencia da função std::vector::data().
*/
class DEEPFW_CORELIBRARY_PUBLIC byte_array /* TODO: adicionar suporte a Allocator */
{
    /*
    * No padrão do C++ está definido que o retorno do sizeof() é a quantidade de bytes
    * do tipo informado no parâmetro e que o valor retornado para os tipos char, unsigned char
    * e signed char deve ser sempre 1 (§ 5.3.3/1). Isso leva a entender que, independente
    * do número de bits que compoem o byte (ver macro CHAR_BIT), o tamanho dos tipos
    * char, unsigned char e signed char serão sempre 1 byte.
    */
    typedef unsigned char byte_type;
    typedef std::vector<byte_type> vector_type;

public:
    typedef vector_type::size_type              size_type;
    typedef vector_type::value_type             value_type;
    typedef vector_type::difference_type        difference_type;
    typedef vector_type::reference              reference;
    typedef vector_type::const_reference        const_reference;
    typedef vector_type::pointer                pointer;
    typedef vector_type::const_pointer          const_pointer;
    typedef vector_type::iterator               iterator;
    typedef vector_type::const_iterator         const_iterator;
    typedef vector_type::reverse_iterator       reverse_iterator;
    typedef vector_type::const_reverse_iterator const_reverse_iterator;

    byte_array();
    byte_array(size_type count);
    byte_array(size_type count, byte_type value);
    byte_array(const byte_array &other);
    ~byte_array();

    template <typename InputIterator>
    inline byte_array(InputIterator first, typename deepfw::core::enable_if<
                                               deepfw::core::is_base_of<
                                                   std::input_iterator_tag,
                                                   typename std::iterator_traits<InputIterator>::iterator_category
                                               >::value,
                                               InputIterator
                                           >::type last)
        : vector_(first, last)
    {
    }

    iterator begin(); /* [C++11]: noexcept */
    const_iterator begin() const; /* [C++11]: noexcept */
    const_iterator cbegin() const; /* [C++11]: noexcept */

    iterator end(); /* [C++11]: noexcept */
    const_iterator end() const; /* [C++11]: noexcept */
    const_iterator cend() const; /* [C++11]: noexcept */

    reverse_iterator rbegin(); /* [C++11]: noexcept */
    const_reverse_iterator rbegin() const; /* [C++11]: noexcept */
    const_reverse_iterator crbegin() const; /* [C++11]: noexcept */

    reverse_iterator rend(); /* [C++11]: noexcept */
    const_reverse_iterator rend() const; /* [C++11]: noexcept */
    const_reverse_iterator crend() const; /* [C++11]: noexcept */

    void assign(size_type count, byte_type value);

    template <typename InputIterator>
    inline void assign(InputIterator first, InputIterator last) {
        this->vector_.assign(first, last);
    }

    reference at(size_type pos);
    const_reference at(size_type pos) const;

    pointer data(); /* [C++11]: noexcept */
    const_pointer data() const; /* [C++11]: noexcept */

    reference front();
    const_reference front() const;

    reference back();
    const_reference back() const;

    void clear(); /* [C++11]: noexcept */
    void reserve(size_type new_capacity);
    iterator insert(const_iterator pos, byte_type value);
    iterator insert(const_iterator pos, size_type count, byte_type value);

    template <typename InputIterator>
    inline iterator insert(const_iterator pos, InputIterator first, InputIterator last) /* [C++11]: just call insert() from vector */ {
        const deepfw::core::byte_array::difference_type diff = std::distance(this->cbegin(), pos);

        this->vector_.insert(this->remove_const_from_iterator(pos), first, last);

        deepfw::core::byte_array::iterator it = this->begin();

        std::advance(it, diff);

        return it;
    }

    iterator erase(const_iterator pos);
    iterator erase(const_iterator first, const_iterator last);
    void push_back(byte_type value);
    void pop_back();
    void resize(size_type count);
    void resize(size_type count, byte_type value);
    void swap(byte_array &other);

    bool empty() const; /* [C++11]: noexcept */
    size_type size() const; /* [C++11]: noexcept */
    size_type max_size() const; /* [C++11]: noexcept */
    size_type capacity() const; /* [C++11]: noexcept */

    byte_array &operator=(const byte_array &other);

    reference operator[](size_type pos);
    const_reference operator[](size_type pos) const;

private:
    iterator remove_const_from_iterator(const_iterator it); /* const_iterator --> iterator unsing erase */

    vector_type vector_;
};

} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_BYTE_ARRAY_HPP_INCLUDED */
