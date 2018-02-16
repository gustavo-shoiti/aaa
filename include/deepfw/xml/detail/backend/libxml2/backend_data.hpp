#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/node_type.hpp"
#include "deepfw/xml/detail/backend_storage.hpp"

#include "deep/launcher/libxml2/functions.hpp"

#include <type_traits>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

struct move_backend_data_t {};

class DEEPBASE_XMLLIBRARY_HIDDEN backend_data
{
    struct ref_type {
        ref_type() : foreign_(false), count_(1) {}

        bool foreign_;
        unsigned int count_;
    };

public:
    inline explicit backend_data(deepfw::xml::node_type t) : type_(t), node_(nullptr), ref_(nullptr) {}
    inline explicit backend_data(deepfw::xml::detail::backend::libxml2::move_backend_data_t, deepfw::xml::detail::backend::libxml2::backend_data &d)
        : type_(d.type_), node_(d.node_), ref_(d.ref_)
    {
        d.node_ = nullptr;
        d.ref_ = nullptr;
    }

    inline backend_data(const backend_data &other)
        : type_(other.type_), node_(other.node_), ref_(nullptr)
    {
        if(this->node_ != nullptr) {
            other.ref();
            this->ref_ = other.ref_;
        }
    }

    inline ~backend_data() {
        if(this->ref_ != nullptr && this->ref_->count_ == 0) {
            delete this->ref_;
            this->ref_ = nullptr;
        }
    }

    /* FIXME: estas operações tem que ser atomica */
    inline void ref() const {
        if(this->ref_ == nullptr)
            this->ref_ = new deepfw::xml::detail::backend::libxml2::backend_data::ref_type;

        this->ref_->count_++;
    }

    inline unsigned int deref() const {
        if(this->ref_ == nullptr)
            return 0;

        return --this->ref_->count_;
    }

    inline bool is_foreign() const {
        return this->ref_ != nullptr && this->ref_->foreign_;
    }

    inline void make_foreign() {
        if(this->ref_ == nullptr)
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

struct DEEPBASE_XMLLIBRARY_HIDDEN backend_iterator_data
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
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED */
