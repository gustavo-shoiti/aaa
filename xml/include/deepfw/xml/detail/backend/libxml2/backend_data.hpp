#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend_storage.hpp"
#include "deepfw/xml/detail/backend/node_type.hpp"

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

template <typename T> class backend_data_helper;

template <>
class backend_data_helper<deepfw::xml::detail::backend_storage &>
{
public:
    inline backend_data_helper(deepfw::xml::detail::backend_storage &s) /* [C++11]: noexcept */ : storage_(&s) {}

    inline deepfw::xml::detail::backend::libxml2::backend_data *get() const /* [C++11]: noexcept */ {
        return reinterpret_cast<deepfw::xml::detail::backend::libxml2::backend_data *>(this->storage_->data_);
    }

    inline deepfw::xml::detail::backend::libxml2::backend_data *operator->() const /* [C++11]: noexcept */ {
        return this->get();
    }

    inline deepfw::xml::detail::backend::libxml2::backend_data &operator*() const /* [C++11]: noexcept */ {
        return *reinterpret_cast<deepfw::xml::detail::backend::libxml2::backend_data *>(this->storage_->data_);
    }

    inline backend_data_helper &operator=(deepfw::xml::detail::backend::libxml2::backend_data *p) /* [C++11]: noexcept */ {
        this->storage_->data_ = p;
        return *this;
    }

private:
    deepfw::xml::detail::backend_storage *storage_;
};

template <>
class backend_data_helper<const deepfw::xml::detail::backend_storage &>
{
public:
    inline backend_data_helper(const deepfw::xml::detail::backend_storage &s) /* [C++11]: noexcept */ : storage_(&s) {}

    inline const deepfw::xml::detail::backend::libxml2::backend_data *get() const /* [C++11]: noexcept */ {
        return reinterpret_cast<deepfw::xml::detail::backend::libxml2::backend_data *>(this->storage_->data_);
    }

    inline const deepfw::xml::detail::backend::libxml2::backend_data *operator->() const /* [C++11]: noexcept */ {
        return this->get();
    }

    inline const deepfw::xml::detail::backend::libxml2::backend_data &operator*() const /* [C++11]: noexcept */ {
        return *reinterpret_cast<deepfw::xml::detail::backend::libxml2::backend_data *>(this->storage_->data_);
    }

private:
    const deepfw::xml::detail::backend_storage *storage_;
};

template <typename T, typename U>
inline bool operator==(const deepfw::xml::detail::backend::libxml2::backend_data_helper<T> &a, const deepfw::xml::detail::backend::libxml2::backend_data_helper<U> &b) /* [C++11]: noexcept */
{
    return a.operator->() == b.operator->();
}

template <typename T>
inline bool operator==(const deepfw::xml::detail::backend::libxml2::backend_data_helper<T> &a, const deepfw::xml::detail::backend::libxml2::backend_data *b) /* [C++11]: noexcept */
{
    return a.operator->() == b;
}

template <typename T>
inline bool operator==(const deepfw::xml::detail::backend::libxml2::backend_data *a, const deepfw::xml::detail::backend::libxml2::backend_data_helper<T> &b) /* [C++11]: noexcept */
{
    return a == b.operator->();
}

template <typename T, typename U>
inline bool operator!=(const deepfw::xml::detail::backend::libxml2::backend_data_helper<T> &a, const deepfw::xml::detail::backend::libxml2::backend_data_helper<U> &b) /* [C++11]: noexcept */
{
    return !(a == b);
}

template <typename T>
inline bool operator!=(const deepfw::xml::detail::backend::libxml2::backend_data_helper<T> &a, const deepfw::xml::detail::backend::libxml2::backend_data *b) /* [C++11]: noexcept */
{
    return !(a == b);
}

template <typename T>
inline bool operator!=(const deepfw::xml::detail::backend::libxml2::backend_data *a, const deepfw::xml::detail::backend::libxml2::backend_data_helper<T> &b) /* [C++11]: noexcept */
{
    return !(a == b);
}

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED */
