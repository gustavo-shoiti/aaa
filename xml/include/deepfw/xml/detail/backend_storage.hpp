#ifndef __DEEPFW_XML_DETAIL_BACKEND_STORAGE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_STORAGE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/node_storage.hpp"

namespace deepfw {
namespace xml {
namespace detail {

template <typename BackendData, typename NodeStorage, bool UsePointer = (sizeof(BackendData) > sizeof(typename NodeStorage::object_type)) ||
                                                                        (deepfw::core::alignment_of<BackendData>::value > deepfw::core::alignment_of<typename NodeStorage::object_type>::value)>
class backend_storage_impl;

template <typename BackendData, typename NodeStorage>
class backend_storage_impl<BackendData, NodeStorage, true>
{
    typedef typename deepfw::core::aligned_storage<sizeof(BackendData), deepfw::core::alignment_of<BackendData>::value>::type pointer_type;

protected:
    typedef BackendData backend_data_type;
    typedef NodeStorage node_storage_type;

    inline backend_storage_impl(node_storage_type *ns) : storage_(ns) {}

    inline void *allocate() {
        if(this->storage_->ptr_ != DEEPFW_NULLPTR) {
            /* FIXME: throw exception */
        }

        this->storage_->ptr_ = new pointer_type;

        return this->storage_->ptr_;
    }

    inline void deallocate() {
        if(this->storage_->ptr_ == DEEPFW_NULLPTR) {
            /* FIXME: throw exception */
        }

        delete reinterpret_cast<pointer_type *>(this->storage_->ptr_);

        this->storage_->ptr_ = DEEPFW_NULLPTR;
    }

    inline void *get_ptr() const {
        if(this->storage_->ptr_ == DEEPFW_NULLPTR) {
            /* FIXME: throw exception */
        }

        return this->storage_->ptr_;
    }

private:
    node_storage_type *storage_;
};

template <typename BackendData, typename NodeStorage>
class backend_storage_impl<BackendData, NodeStorage, false>
{
protected:
    typedef BackendData backend_data_type;
    typedef NodeStorage node_storage_type;

    inline backend_storage_impl(node_storage_type *ns) : storage_(ns) {}

    inline void *allocate() {
        return this->get_ptr();
    }

    inline void deallocate() {
    }

    inline void *get_ptr() const {
        return &this->storage_->obj_;
    }

private:
    node_storage_type *storage_;
};

template <typename BackendData, typename NodeStorage>
class backend_storage : private deepfw::xml::detail::backend_storage_impl<BackendData, NodeStorage>
{
    typedef deepfw::xml::detail::backend_storage_impl<BackendData, NodeStorage> backend_base_type;

public:
    inline backend_storage(typename backend_base_type::node_storage_type &ns) : backend_base_type(&ns) {}

    inline void construct() {
        /*
        * FIXME: em caso de exception no construtor do backend_base_type::backend_data_type
        *        tem que chamar o deallocate()
        */
        new (this->allocate()) typename backend_base_type::backend_data_type();
    }

    template <typename Arg0>
    inline void construct(Arg0 a0) {
        new (this->allocate()) typename backend_base_type::backend_data_type(static_cast<Arg0>(a0));
    }

    template <typename Arg0, typename Arg1>
    inline void construct(Arg0 a0, Arg1 a1) {
        new (this->allocate()) typename backend_base_type::backend_data_type(static_cast<Arg0>(a0),
                                                                             static_cast<Arg1>(a1));
    }

    template <typename Arg0, typename Arg1, typename Arg2>
    inline void construct(Arg0 a0, Arg1 a1, Arg2 a2) {
        new (this->allocate()) typename backend_base_type::backend_data_type(static_cast<Arg0>(a0),
                                                                             static_cast<Arg1>(a1),
                                                                             static_cast<Arg2>(a2));
    }

    inline void destruct() {
        this->get()->backend_base_type::backend_data_type::~backend_data_type();
        this->deallocate();
    }

    inline typename backend_base_type::backend_data_type *get() const {
        return reinterpret_cast<typename backend_base_type::backend_data_type *>(this->get_ptr());
    }

    inline typename backend_base_type::backend_data_type *operator->() const {
        return this->get();
    }

    inline typename backend_base_type::backend_data_type &operator*() const {
        return *(this->get());
    }
};

} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_STORAGE_HPP_INCLUDED */
