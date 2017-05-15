#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend_storage.hpp"
#include "deepfw/xml/detail/backend/node_type.hpp"

#include "deepfw/core/type_traits.hpp"

#include <libxml/tree.h>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

class DEEPFW_XMLLIBRARY_PRIVATE backend_data
{
public:
    explicit backend_data(deepfw::xml::detail::backend::node_type t) : foreign_(false), type_(t), node_(DEEPFW_NULLPTR), ref_(1) {}

    /* FIXME: estas operações tem que ser atomica */
    void ref() { this->ref_++; }
    unsigned int deref() { return --this->ref_; }

    bool foreign_;
    const deepfw::xml::detail::backend::node_type type_;

    union {
        xmlNode *node_;
        xmlDoc *document_;
    };

private:
    unsigned int ref_;
};

struct DEEPFW_XMLLIBRARY_PRIVATE backend_iterator_data
{
    xmlNode *current_;
    xmlNode *previous_;
};

template <typename S, typename D> class backend_data_helper_impl
{
public:
    typedef D data_type;
    typedef S storage_type;

    inline backend_data_helper_impl(S &s) /* [C++11]: noexcept */ : storage_(&s) {}

    inline D *get() const /* [C++11]: noexcept */ {
        return reinterpret_cast<D *>(this->storage_->data_);
    }

    inline D *operator->() const /* [C++11]: noexcept */ {
        return this->get();
    }

    inline D &operator*() const /* [C++11]: noexcept */ {
        return *this->get();
    }

    /* Utilizando template aqui para instanciar o operator= somente quando for requisitado */
    template <typename U>
    inline typename deepfw::core::enable_if<!deepfw::core::is_const<S>::value && deepfw::core::is_same<typename deepfw::core::remove_cv<U>::type,
                                                                                                       typename deepfw::core::remove_cv<D>::type>::value,
                                            backend_data_helper_impl &
    >::type operator=(U *p) /* [C++11]: noexcept */ {
        this->storage_->data_ = p;
        return *this;
    }

    inline backend_data_helper_impl &operator=(DEEPFW_NULLPTR_T) /* [C++11]: noexcept */ {
        this->storage_->data_ = DEEPFW_NULLPTR;
        return *this;
    }

private:
    S *storage_;
};

template <typename S1, typename S2, typename D>
inline bool operator==(const deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S1, D> &a,
                       const deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S2, D> &b) /* [C++11]: noexcept */
{
    return a.operator->() == b.operator->();
}

template <typename S, typename D>
inline bool operator==(const deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S, D> &a,
                       const typename deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S, D>::data_type *b) /* [C++11]: noexcept */
{
    return a.operator->() == b;
}

template <typename S, typename D>
inline bool operator==(const typename deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S, D>::data_type *a,
                       const deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S, D> &b) /* [C++11]: noexcept */
{
    return a == b.operator->();
}

template <typename S1, typename S2, typename D>
inline bool operator!=(const deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S1, D> &a,
                       const deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S2, D> &b) /* [C++11]: noexcept */
{
    return !(a == b);
}

template <typename S, typename D>
inline bool operator!=(const deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S, D> &a,
                       const typename deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S, D>::data_type *b) /* [C++11]: noexcept */
{
    return !(a == b);
}

template <typename S, typename D>
inline bool operator!=(const typename deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S, D>::data_type *a,
                       const deepfw::xml::detail::backend::libxml2::backend_data_helper_impl<S, D> &b) /* [C++11]: noexcept */
{
    return !(a == b);
}

typedef backend_data_helper_impl<deepfw::xml::detail::backend_storage, deepfw::xml::detail::backend::libxml2::backend_data> backend_data_helper;
typedef backend_data_helper_impl<const deepfw::xml::detail::backend_storage, const deepfw::xml::detail::backend::libxml2::backend_data> const_backend_data_helper;

typedef backend_data_helper_impl<deepfw::xml::detail::backend_iterator_storage, deepfw::xml::detail::backend::libxml2::backend_iterator_data> backend_iterator_data_helper;
typedef backend_data_helper_impl<const deepfw::xml::detail::backend_iterator_storage, const deepfw::xml::detail::backend::libxml2::backend_iterator_data> const_backend_iterator_data_helper;

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED */
