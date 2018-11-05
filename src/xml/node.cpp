#include "deep/xml/node.hpp"
#include "deep/xml/text.hpp"
#include "deep/xml/cdata_section.hpp"
#include "deep/xml/element.hpp"

namespace {

template <typename T> struct deep_xml_node_type_to_enum;

template <>
struct deep_xml_node_type_to_enum<deep::xml::text>
    : std::integral_constant<deep::xml::node_type, deep::xml::node_type::text>
{
};

template <>
struct deep_xml_node_type_to_enum<deep::xml::cdata_section>
    : std::integral_constant<deep::xml::node_type, deep::xml::node_type::cdata_section>
{
};

template <>
struct deep_xml_node_type_to_enum<deep::xml::element>
    : std::integral_constant<deep::xml::node_type, deep::xml::node_type::element>
{
};

struct deep_xml_node_function_table {
    void (*move_constructor_)(void *, void *) = nullptr;
    void (*copy_constructor_)(void *, const void *) = nullptr;
    void (*destructor_)(void *) = nullptr;
    void (*move_assignment_)(void *, void *) = nullptr;
    void (*copy_assignment_)(void *, const void *) = nullptr;
};

template <typename T>
deep_xml_node_function_table deep_xml_get_node_function_table_impl()
{
    deep_xml_node_function_table table;

    table.move_constructor_ = [](void *target, void *source) {
        new (target) T(std::move(*reinterpret_cast<T *>(source)));
    };

    table.copy_constructor_ = [](void *target, const void *source) {
        new (target) T(*reinterpret_cast<const T *>(source));
    };

    table.destructor_ = [](void *p) {
        reinterpret_cast<T *>(p)->~T();
    };

    table.move_assignment_ = [](void *target, void *source) {
        *reinterpret_cast<T *>(target) = std::move(*reinterpret_cast<T *>(source));
    };

    table.copy_assignment_ = [](void *target, const void *source) {
        *reinterpret_cast<T *>(target) = *reinterpret_cast<const T *>(source);
    };

    return table;
}

deep_xml_node_function_table deep_xml_get_node_function_table(deep::xml::node_type type)
{
    switch(type) {
    case deep::xml::node_type::text:
        return deep_xml_get_node_function_table_impl<deep::xml::text>();

    case deep::xml::node_type::cdata_section:
        return deep_xml_get_node_function_table_impl<deep::xml::cdata_section>();

    case deep::xml::node_type::element:
        return deep_xml_get_node_function_table_impl<deep::xml::element>();
    }

    return {};
}

}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::node::data
{
public:
    data() noexcept;
    data(data &&other);
    data(const data &other);
    ~data();

    template <typename T>
    explicit data(T &&value) : data() {
        this->assign(std::forward<T>(value));
    }

    deep::xml::node_type get_type() const noexcept;

    template <typename T> T *as() noexcept {
        if(this->type_ == deep_xml_node_type_to_enum<T>::value)
            return reinterpret_cast<T *>(this->get_active_union_member());

        return nullptr;
    }

    template <typename T> const T *as() const noexcept {
        if(this->type_ == deep_xml_node_type_to_enum<T>::value)
            return reinterpret_cast<const T *>(this->get_active_union_member());

        return nullptr;
    }

    data &operator=(data &&other);
    data &operator=(const data &other);

private:
    void destruct();
    void *get_union_member(deep::xml::node_type other_type) noexcept;
    const void *get_union_member(deep::xml::node_type other_type) const noexcept;
    void *get_active_union_member() noexcept;
    const void *get_active_union_member() const noexcept;
    /*
    * ATENÇÃO!!! O overload da função assign_impl que aceita um 'void *' (não const) considera que o objeto está sendo movido.
    */
    void assign_impl(deep::xml::node_type type, void *value);
    void assign_impl(deep::xml::node_type type, const void *value);

    template <typename T>
    void assign(T &&value) {
        this->assign_impl(deep_xml_node_type_to_enum<std::decay_t<T>>::value, &value);
    }

    bool has_value_;
    deep::xml::node_type type_;
    union {
        char dummy_;
        deep::xml::text text_;
        deep::xml::cdata_section cdata_;
        deep::xml::element element_;
    };
};

deep::xml::node::node(deep::xml::text &&t)
    : impl_(deep::core::in_place_t(), std::move(t))
{
}

deep::xml::node::node(const deep::xml::text &t)
    : impl_(deep::core::in_place_t(), t)
{
}

deep::xml::node::node(deep::xml::cdata_section &&cdata)
    : impl_(deep::core::in_place_t(), std::move(cdata))
{
}

deep::xml::node::node(const deep::xml::cdata_section &cdata)
    : impl_(deep::core::in_place_t(), cdata)
{
}

deep::xml::node::node(deep::xml::element &&e)
    : impl_(deep::core::in_place_t(), std::move(e))
{
}

deep::xml::node::node(const deep::xml::element &e)
    : impl_(deep::core::in_place_t(), e)
{
}

deep::xml::node::node(deep::xml::node &&) = default;
deep::xml::node::node(const deep::xml::node &) = default;
deep::xml::node::~node() = default;

deep::xml::node_type deep::xml::node::get_type() const noexcept
{
    return this->impl_->get_type();
}

deep::xml::text *deep::xml::node::as_text() noexcept
{
    return this->impl_->as<deep::xml::text>();
}

const deep::xml::text *deep::xml::node::as_text() const noexcept
{
    return this->impl_->as<deep::xml::text>();
}

deep::xml::cdata_section *deep::xml::node::as_cdata_section() noexcept
{
    return this->impl_->as<deep::xml::cdata_section>();
}

const deep::xml::cdata_section *deep::xml::node::as_cdata_section() const noexcept
{
    return this->impl_->as<deep::xml::cdata_section>();
}

deep::xml::element *deep::xml::node::as_element() noexcept
{
    return this->impl_->as<deep::xml::element>();
}

const deep::xml::element *deep::xml::node::as_element() const noexcept
{
    return this->impl_->as<deep::xml::element>();
}

deep::xml::node &deep::xml::node::operator=(deep::xml::node &&) = default;
deep::xml::node &deep::xml::node::operator=(const deep::xml::node &) = default;

/*** data ***/
deep::xml::node::data::data() noexcept
    : has_value_(false)
{
}

deep::xml::node::data::data(deep::xml::node::data &&other)
    : data()
{
    *this = std::move(other);
}

deep::xml::node::data::data(const deep::xml::node::data &other)
    : data()
{
    *this = other;
}

deep::xml::node::data::~data()
{
    this->destruct();
}

deep::xml::node_type deep::xml::node::data::get_type() const noexcept
{
    return this->type_;
}

deep::xml::node::data &deep::xml::node::data::operator=(deep::xml::node::data &&other)
{
    if(other.has_value_)
        this->assign_impl(other.type_, other.get_active_union_member());
    else
        this->destruct();

    return *this;
}

deep::xml::node::data &deep::xml::node::data::operator=(const deep::xml::node::data &other)
{
    if(other.has_value_)
        this->assign_impl(other.type_, other.get_active_union_member());
    else
        this->destruct();

    return *this;
}

void deep::xml::node::data::destruct()
{
    if(!this->has_value_)
        return;

    this->has_value_ = false;

    deep_xml_get_node_function_table(this->type_).destructor_(this->get_union_member(this->type_));
}

void *deep::xml::node::data::get_union_member(deep::xml::node_type other_type) noexcept
{
    switch(other_type) {
    case deep::xml::node_type::text:
        return &this->text_;

    case deep::xml::node_type::cdata_section:
        return &this->cdata_;

    case deep::xml::node_type::element:
        return &this->element_;
    }

    return nullptr;
}

const void *deep::xml::node::data::get_union_member(deep::xml::node_type other_type) const noexcept
{
    switch(other_type) {
    case deep::xml::node_type::text:
        return &this->text_;

    case deep::xml::node_type::cdata_section:
        return &this->cdata_;

    case deep::xml::node_type::element:
        return &this->element_;
    }

    return nullptr;
}

void *deep::xml::node::data::get_active_union_member() noexcept
{
    if(!this->has_value_)
        return nullptr;

    return this->get_union_member(this->type_);
}

const void *deep::xml::node::data::get_active_union_member() const noexcept
{
    if(!this->has_value_)
        return nullptr;

    return this->get_union_member(this->type_);
}

void deep::xml::node::data::assign_impl(deep::xml::node_type type, void *value)
{
    if(this->has_value_ && this->type_ == type) {
        deep_xml_get_node_function_table(this->type_).move_assignment_(this->get_active_union_member(), value);
        return;
    }

    this->destruct();

    deep_xml_get_node_function_table(type).move_constructor_(this->get_union_member(type), value);

    this->type_ = type;
    this->has_value_ = true;
}

void deep::xml::node::data::assign_impl(deep::xml::node_type type, const void *value)
{
    if(this->has_value_ && this->type_ == type) {
        deep_xml_get_node_function_table(this->type_).copy_assignment_(this->get_active_union_member(), value);
        return;
    }

    this->destruct();

    deep_xml_get_node_function_table(type).copy_constructor_(this->get_union_member(type), value);

    this->type_ = type;
    this->has_value_ = true;
}
