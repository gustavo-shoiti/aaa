#include "deepfw/xml/detail/node_ref.hpp"
#include "deepfw/xml/node.hpp"
#include "deepfw/xml/document.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/detail/backend/backend_context.hpp"

#include "deepfw/core/type_traits.hpp"

namespace {

template <bool HasEnoughSize, bool HasEnoughAlignment> struct __check_node_ref_attribute_helper;
template <> struct __check_node_ref_attribute_helper<true, true> {};

template <unsigned AvailableSize, unsigned AvailableAlignment> struct __check_node_ref_attribute
{
    static const bool has_enough_size = AvailableSize >= sizeof(deepfw::xml::node) &&
                                        AvailableSize >= sizeof(deepfw::xml::document) &&
                                        AvailableSize >= sizeof(deepfw::xml::element);

    static const bool has_enough_alignment = AvailableAlignment >= deepfw::core::alignment_of<deepfw::xml::node>::value &&
                                             AvailableAlignment >= deepfw::core::alignment_of<deepfw::xml::document>::value &&
                                             AvailableAlignment >= deepfw::core::alignment_of<deepfw::xml::element>::value;

    typedef __check_node_ref_attribute_helper<has_enough_size, has_enough_alignment> type;
};

//template <unsigned> struct A;
//
//A<sizeof(deepfw::xml::document)> aaa;

template <typename T>
static void __node_ref_deleter(void *ptr)
{
    reinterpret_cast<T *>(ptr)->~T();
}

}

deepfw::xml::detail::node_ref::~node_ref()
{
    if(this->deleter_ != DEEPFW_NULLPTR)
        this->deleter_(&this->obj_);
}

bool deepfw::xml::detail::node_ref::owns_reference() const
{
    return this->deleter_ != DEEPFW_NULLPTR;
}

deepfw::xml::detail::node_ref deepfw::xml::detail::node_ref::from_storage(deepfw::xml::detail::backend::generic_storage &storage, deepfw::xml::detail::backend::backend_context &ctx)
{
    {
        /*
        * Se estiver acontecendo um erro de compilação na definição dessa variavel
        * é necessário aumentar o tamanho e/ou o alinhamento do deepfw::xml::detail::node_ref::__storage_type
        */
        __check_node_ref_attribute<sizeof(deepfw::xml::detail::node_ref::__storage_type),
                                   deepfw::core::alignment_of<deepfw::xml::detail::node_ref::__storage_type>::value>::type check_attr;

        (void) check_attr;
    }

    deepfw::xml::detail::node_ref r;

    switch(DEEPFW_SCOPEDENUM_GET(ctx.get_node_handler().get_node_type(storage))) {
    case deepfw::xml::detail::backend::node_type::document: {
        deepfw::xml::detail::backend::generic_storage ref_storage;

        ctx.get_document_handler().construct_ref(ref_storage, storage);

        new (&r.obj_) deepfw::xml::document(ctx, ref_storage);
        r.deleter_ = &__node_ref_deleter<deepfw::xml::document>;
        break;
    }

    case deepfw::xml::detail::backend::node_type::element: {
        deepfw::xml::detail::backend::generic_storage ref_storage;

        ctx.get_element_handler().construct_ref(ref_storage, storage);

        new (&r.obj_) deepfw::xml::element(ctx, ref_storage);
        r.deleter_ = &__node_ref_deleter<deepfw::xml::element>;
        break;
    }
    }

    return r;
}

deepfw::xml::detail::node_ref::node_ref() : deleter_(DEEPFW_NULLPTR)
{
}
