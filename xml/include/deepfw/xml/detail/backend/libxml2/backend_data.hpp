#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/node_type.hpp"
#include "deepfw/xml/detail/backend_storage.hpp"

#include "deepfw/core/type_traits.hpp"

#include <libxml/tree.h>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

struct move_backend_data_t {};

class DEEPFW_XMLLIBRARY_PRIVATE backend_data
{
    struct ref_type {
        ref_type() : foreign_(false), count_(1) {}

        bool foreign_;
        unsigned int count_;
    };

public:
    inline explicit backend_data(deepfw::xml::node_type t) : type_(t), node_(DEEPFW_NULLPTR), ref_(DEEPFW_NULLPTR) {}
    inline explicit backend_data(deepfw::xml::detail::backend::libxml2::move_backend_data_t, deepfw::xml::detail::backend::libxml2::backend_data &d)
        : type_(d.type_), node_(d.node_), ref_(d.ref_)
    {
        d.node_ = DEEPFW_NULLPTR;
        d.ref_ = DEEPFW_NULLPTR;
    }

    inline backend_data(const backend_data &other)
        : type_(other.type_), node_(other.node_), ref_(DEEPFW_NULLPTR)
    {
        if(this->node_ != DEEPFW_NULLPTR) {
            other.ref();
            this->ref_ = other.ref_;
        }
    }

    inline ~backend_data() {
        if(this->ref_ != DEEPFW_NULLPTR && this->ref_->count_ == 0) {
            delete this->ref_;
            this->ref_ = DEEPFW_NULLPTR;
        }
    }

    /* FIXME: estas operações tem que ser atomica */
    inline void ref() const {
        if(this->ref_ == DEEPFW_NULLPTR)
            this->ref_ = new deepfw::xml::detail::backend::libxml2::backend_data::ref_type;

        this->ref_->count_++;
    }

    inline unsigned int deref() const {
        if(this->ref_ == DEEPFW_NULLPTR)
            return 0;

        return --this->ref_->count_;
    }

    inline bool is_foreign() const {
        return this->ref_ != DEEPFW_NULLPTR && this->ref_->foreign_;
    }

    inline void make_foreign() {
        if(this->ref_ == DEEPFW_NULLPTR)
            this->ref_ = new deepfw::xml::detail::backend::libxml2::backend_data::ref_type;

        this->ref_->foreign_ = true;
    }

    const deepfw::xml::node_type type_;

    union {
        xmlNode *node_;
        xmlDoc *document_;
    };

private:
    mutable ref_type *ref_;
};

struct DEEPFW_XMLLIBRARY_PRIVATE backend_iterator_data
{
    xmlNode *current_;
    xmlNode *previous_;
};

typedef deepfw::xml::detail::backend_storage<deepfw::xml::detail::backend::libxml2::backend_data, deepfw::xml::detail::node_storage> backend_data_helper;
typedef deepfw::xml::detail::backend_storage<const deepfw::xml::detail::backend::libxml2::backend_data, const deepfw::xml::detail::node_storage> const_backend_data_helper;

typedef deepfw::xml::detail::backend_storage<deepfw::xml::detail::backend::libxml2::backend_iterator_data, deepfw::xml::detail::node_iterator_storage> backend_iterator_data_helper;
typedef deepfw::xml::detail::backend_storage<const deepfw::xml::detail::backend::libxml2::backend_iterator_data, const deepfw::xml::detail::node_iterator_storage> const_backend_iterator_data_helper;

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED */
