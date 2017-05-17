#include "deepfw/xml/node_ref.hpp"
#include "deepfw/xml/node.hpp"
#include "deepfw/xml/document.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/text.hpp"
#include "deepfw/xml/cdata_section.hpp"
#include "deepfw/xml/detail/backend.hpp"

#include "deepfw/core/type_traits.hpp"
#include "deepfw/core/static_assert.hpp"

class deepfw::xml::node_ref::impl
{
public:
    template <typename T>
    static inline deepfw::xml::node_ref::__func_table construct_obj(deepfw::xml::node_ref::__storage_type &obj,
                                                                    deepfw::xml::detail::backend_storage &storage,
                                                                    deepfw::xml::detail::backend_context &ctx)
    {
        new (&obj) T(deepfw::xml::detail::adopt_storage_t(), ctx, storage);

        deepfw::xml::node_ref::__func_table ft;

        ft.copy_ = &deepfw::xml::node_ref::impl::copy_obj<T>;
        ft.deleter_ = &deepfw::xml::node_ref::impl::destruct_obj<T>;

        return ft;
    }

private:
    template <typename T>
    static void destruct_obj(deepfw::xml::node_ref::__storage_type *p) {
        reinterpret_cast<T *>(p)->~T();
    }

    template <typename T>
    static void copy_obj(deepfw::xml::node_ref::__storage_type *t,  deepfw::xml::node_ref::__storage_type *s) {
        new (t) T(deepfw::xml::detail::share_storage_t(), reinterpret_cast<T *>(s)->get_context(), reinterpret_cast<T *>(s)->get_storage());
    }
};

deepfw::xml::node_ref::node_ref()
{
    static const bool has_enough_size = sizeof(deepfw::xml::node_ref::__storage_type) >= sizeof(deepfw::xml::document) &&
                                        sizeof(deepfw::xml::node_ref::__storage_type) >= sizeof(deepfw::xml::element);

    static const bool has_enough_alignment = deepfw::core::alignment_of<deepfw::xml::node_ref::__storage_type>::value >= deepfw::core::alignment_of<deepfw::xml::document>::value &&
                                             deepfw::core::alignment_of<deepfw::xml::node_ref::__storage_type>::value >= deepfw::core::alignment_of<deepfw::xml::element>::value;

    DEEPFW_STATIC_ASSERT_FUNC(has_enough_size && has_enough_alignment, "O tamanho ou alinhamento de deepfw::xml::node_ref::__storage_type precisa ser maior");
}

deepfw::xml::node_ref::node_ref(deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx)
{
    switch(DEEPFW_SCOPEDENUM_GET(ctx.get_node_handler().get_node_type(storage))) {
    case deepfw::xml::node_type::document:
        this->func_ = deepfw::xml::node_ref::impl::construct_obj<deepfw::xml::document>(this->obj_, storage, ctx);
        break;

    case deepfw::xml::node_type::element:
        this->func_ = deepfw::xml::node_ref::impl::construct_obj<deepfw::xml::element>(this->obj_, storage, ctx);
        break;

    case deepfw::xml::node_type::text:
        this->func_ = deepfw::xml::node_ref::impl::construct_obj<deepfw::xml::text>(this->obj_, storage, ctx);
        break;

    case deepfw::xml::node_type::cdata_section:
        this->func_ = deepfw::xml::node_ref::impl::construct_obj<deepfw::xml::cdata_section>(this->obj_, storage, ctx);
        break;
    }
}

deepfw::xml::node_ref::node_ref(const deepfw::xml::node_ref &other) : func_(other.func_)
{
    if(this->func_.copy_ != DEEPFW_NULLPTR)
        this->func_.copy_(&this->obj_, &other.obj_);
}

deepfw::xml::node_ref::~node_ref()
{
    if(this->func_.deleter_ != DEEPFW_NULLPTR)
        this->func_.deleter_(&this->obj_);
}

bool deepfw::xml::node_ref::owns_reference() const
{
    return this->func_.deleter_ != DEEPFW_NULLPTR;
}

deepfw::xml::node &deepfw::xml::node_ref::get_node()
{
    return reinterpret_cast<deepfw::xml::node &>(this->obj_);
}

const deepfw::xml::node &deepfw::xml::node_ref::get_node() const
{
    return reinterpret_cast<const deepfw::xml::node &>(this->obj_);
}

deepfw::xml::node_ref &deepfw::xml::node_ref::operator=(const deepfw::xml::node_ref &other)
{
    if(this->func_.deleter_ != DEEPFW_NULLPTR)
        this->func_.deleter_(&this->obj_);

    this->func_ = other.func_;

    if(this->func_.copy_ != DEEPFW_NULLPTR)
        this->func_.copy_(&this->obj_, &other.obj_);

    return *this;
}

/*** const_node_ref ***/
deepfw::xml::const_node_ref::const_node_ref()
{
}

deepfw::xml::const_node_ref::const_node_ref(const deepfw::xml::node_ref &r) : ref_(r)
{
}

deepfw::xml::const_node_ref::const_node_ref(const deepfw::xml::const_node_ref &other) : ref_(other.ref_)
{
}

deepfw::xml::const_node_ref::~const_node_ref()
{
}

bool deepfw::xml::const_node_ref::owns_reference() const
{
    return this->ref_.owns_reference();
}

const deepfw::xml::node &deepfw::xml::const_node_ref::get_node() const
{
    return this->ref_.get_node();
}

deepfw::xml::const_node_ref &deepfw::xml::const_node_ref::operator=(const deepfw::xml::node_ref &r)
{
    this->ref_ = r;
    return *this;
}

deepfw::xml::const_node_ref &deepfw::xml::const_node_ref::operator=(const deepfw::xml::const_node_ref &other)
{
    this->ref_ = other.ref_;
    return *this;
}
