#include "deepfw/xml/node_ref.hpp"
#include "deepfw/xml/node.hpp"
#include "deepfw/xml/document.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/text.hpp"
#include "deepfw/xml/cdata_section.hpp"
#include "deepfw/xml/detail/backend.hpp"

#include "deepfw/core/type_traits.hpp"
#include "deepfw/core/static_assert.hpp"

class DEEPFW_XMLLIBRARY_PRIVATE deepfw::xml::detail::node_ref_base::impl
{
public:
    template <typename U, typename NodeStorage>
    static inline deepfw::xml::detail::node_ref_base::__func_table construct_obj(U u,
                                                                                 deepfw::xml::detail::node_ref_base::__storage_type &obj,
                                                                                 NodeStorage &storage,
                                                                                 deepfw::xml::detail::backend_context &ctx)
    {
        switch(DEEPFW_SCOPEDENUM_GET(ctx.get_node_handler().get_node_type(storage))) {
        case deepfw::xml::node_type::document:
            return deepfw::xml::detail::node_ref_base::impl::construct_obj_impl<deepfw::xml::document>(u, obj, storage, ctx);

        case deepfw::xml::node_type::element:
            return deepfw::xml::detail::node_ref_base::impl::construct_obj_impl<deepfw::xml::element>(u, obj, storage, ctx);

        case deepfw::xml::node_type::text:
            return deepfw::xml::detail::node_ref_base::impl::construct_obj_impl<deepfw::xml::text>(u, obj, storage, ctx);

        case deepfw::xml::node_type::cdata_section:
            return deepfw::xml::detail::node_ref_base::impl::construct_obj_impl<deepfw::xml::cdata_section>(u, obj, storage, ctx);
        }

        /* FIXME: throw exception */
        return deepfw::xml::detail::node_ref_base::__func_table();
    }

private:
    template <typename T, typename U, typename NodeStorage>
    static inline deepfw::xml::detail::node_ref_base::__func_table construct_obj_impl(U u,
                                                                                      deepfw::xml::detail::node_ref_base::__storage_type &obj,
                                                                                      NodeStorage &storage,
                                                                                      deepfw::xml::detail::backend_context &ctx)
    {
        new (&obj) T(u, ctx, storage);

        deepfw::xml::detail::node_ref_base::__func_table ft;

        ft.copy_ = &deepfw::xml::detail::node_ref_base::impl::copy_obj<T>;
        ft.deleter_ = &deepfw::xml::detail::node_ref_base::impl::destruct_obj<T>;

        return ft;
    }

    template <typename T>
    static void destruct_obj(deepfw::xml::detail::node_ref_base::__storage_type *p) {
        reinterpret_cast<T *>(p)->~T();
    }

    template <typename T>
    static void copy_obj(deepfw::xml::detail::node_ref_base::__storage_type *t,  deepfw::xml::detail::node_ref_base::__storage_type *s) {
        new (t) T(deepfw::xml::detail::share_storage_t(), reinterpret_cast<T *>(s)->get_context(), reinterpret_cast<T *>(s)->get_storage());
    }
};

deepfw::xml::detail::node_ref_base::node_ref_base()
{
    /* FIXME: deixar o type_list da variant public e utiliza-lo aqui. Fazer dar erro quando não estiverem todos os tipos listados. */

    static const bool has_enough_size = sizeof(deepfw::xml::detail::node_ref_base::__storage_type) >= sizeof(deepfw::xml::document) &&
                                        sizeof(deepfw::xml::detail::node_ref_base::__storage_type) >= sizeof(deepfw::xml::element) &&
                                        sizeof(deepfw::xml::detail::node_ref_base::__storage_type) >= sizeof(deepfw::xml::text) &&
                                        sizeof(deepfw::xml::detail::node_ref_base::__storage_type) >= sizeof(deepfw::xml::cdata_section);

    static const bool has_enough_alignment = deepfw::core::alignment_of<deepfw::xml::detail::node_ref_base::__storage_type>::value >= deepfw::core::alignment_of<deepfw::xml::document>::value &&
                                             deepfw::core::alignment_of<deepfw::xml::detail::node_ref_base::__storage_type>::value >= deepfw::core::alignment_of<deepfw::xml::element>::value &&
                                             deepfw::core::alignment_of<deepfw::xml::detail::node_ref_base::__storage_type>::value >= deepfw::core::alignment_of<deepfw::xml::text>::value &&
                                             deepfw::core::alignment_of<deepfw::xml::detail::node_ref_base::__storage_type>::value >= deepfw::core::alignment_of<deepfw::xml::cdata_section>::value;

    DEEPFW_STATIC_ASSERT_FUNC(has_enough_size && has_enough_alignment, "O tamanho ou alinhamento de deepfw::xml::detail::node_ref_base::__storage_type precisa ser maior");
}

deepfw::xml::detail::node_ref_base::node_ref_base(const deepfw::xml::detail::node_ref_base &other)
    : func_(other.func_)
{
    this->func_.copy_(&this->obj_, &other.obj_);
}

deepfw::xml::detail::node_ref_base::~node_ref_base()
{
    /*
    * Aqui é o único lugar que o func_.deleter_ é verificado porque pode
    * acontecer de lançar uma exceção durante a construção do node_ref<>, então,
    * este atributo estaria nullptr.
    */
    if(this->func_.deleter_ != DEEPFW_NULLPTR)
        this->func_.deleter_(&this->obj_);
}

void deepfw::xml::detail::node_ref_base::initialize(deepfw::xml::detail::adopt_storage_t as, deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx)
{
    this->func_ = deepfw::xml::detail::node_ref_base::impl::construct_obj(as, this->obj_, storage, ctx);
}

void deepfw::xml::detail::node_ref_base::initialize(deepfw::xml::detail::share_storage_t ss, const deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx)
{
    this->func_ = deepfw::xml::detail::node_ref_base::impl::construct_obj(ss, this->obj_, storage, ctx);
}

void deepfw::xml::detail::node_ref_base::initialize(deepfw::xml::detail::adopt_storage_t as, deepfw::xml::node_type expected, deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx)
{
    if(ctx.get_node_handler().get_node_type(storage) != expected) {
        /* FIXME: throw */
    }

    this->initialize(as, storage, ctx);
}

void deepfw::xml::detail::node_ref_base::initialize(deepfw::xml::detail::share_storage_t ss, deepfw::xml::node_type expected, const deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx)
{
    if(ctx.get_node_handler().get_node_type(storage) != expected) {
        /* FIXME: throw */
    }

    this->initialize(ss, storage, ctx);
}

deepfw::xml::detail::node_ref_base::__storage_type &deepfw::xml::detail::node_ref_base::get_obj()
{
    return this->obj_;
}

const deepfw::xml::detail::node_ref_base::__storage_type &deepfw::xml::detail::node_ref_base::get_obj() const
{
    return this->obj_;
}

deepfw::xml::detail::node_ref_base &deepfw::xml::detail::node_ref_base::operator=(const deepfw::xml::detail::node_ref_base &other)
{
    this->func_.deleter_(&this->obj_);

    this->func_ = other.func_;
    this->func_.copy_(&this->obj_, &other.obj_);

    return *this;
}

deepfw::xml::detail::node_ref_base::__func_table::__func_table()
    : copy_(DEEPFW_NULLPTR), deleter_(DEEPFW_NULLPTR)
{
}
