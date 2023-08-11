#include "deep/xml/node.hpp"
#include "deep/xml/text.hpp"
#include "deep/xml/cdata_section.hpp"
#include "deep/xml/element.hpp"
#include "deep/core/propagate_const.hpp"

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

struct DEEPBASE_XML_VISIBILITY_HIDDEN node_data
{
public:
    node_data() noexcept;
    node_data(node_data &&other) noexcept;
    node_data(const node_data &other);
    ~node_data();

    template <typename T>
    explicit node_data(T &&value) : node_data() {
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

    node_data &operator=(node_data &&other) noexcept;
    node_data &operator=(const node_data &other);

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

}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::node::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<node_data *>;

    static auto &get_storage(deep::xml::node *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::xml::node *i) noexcept {
        return i->impl_;
    }
};

deep::xml::node::node()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::xml::node::node(deep::xml::text &&t)
    : node() 
{
    auto &p = deep::core::pimpl::get(this);
    p = new node_data(std::move(t));
}

deep::xml::node::node(const deep::xml::text &t)
    : node()
{
    auto &p = deep::core::pimpl::get(this);
    p = new node_data(t);
}

deep::xml::node::node(deep::xml::cdata_section &&cdata)
    : node()
{
    auto &p = deep::core::pimpl::get(this);
    p = new node_data(std::move(cdata));
}

deep::xml::node::node(const deep::xml::cdata_section &cdata)
    : node()
{
    auto &p = deep::core::pimpl::get(this);
    p = new node_data(cdata);
}

deep::xml::node::node(deep::xml::element &&e)
    : node()
{
    auto &p = deep::core::pimpl::get(this);
    p = new node_data(std::move(e));
}

deep::xml::node::node(const deep::xml::element &e)
    : node()
{
    auto &p = deep::core::pimpl::get(this);
    p = new node_data(e);
}

deep::xml::node::node(deep::xml::node &&other)
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::xml::node::node(const deep::xml::node &other)
    : node()
{
    auto &other_p = deep::core::pimpl::get(&other);
    auto &p = deep::core::pimpl::get(this);
    p = new node_data(*other_p.get());

}

deep::xml::node::~node()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

deep::xml::node_type deep::xml::node::get_type() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->get_type();
}

deep::xml::text *deep::xml::node::as_text() noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->as<deep::xml::text>();
}

const deep::xml::text *deep::xml::node::as_text() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->as<deep::xml::text>();
}

deep::xml::cdata_section *deep::xml::node::as_cdata_section() noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->as<deep::xml::cdata_section>();
}

const deep::xml::cdata_section *deep::xml::node::as_cdata_section() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->as<deep::xml::cdata_section>();
}

deep::xml::element *deep::xml::node::as_element() noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->as<deep::xml::element>();
}

const deep::xml::element *deep::xml::node::as_element() const noexcept
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->as<deep::xml::element>();
}

deep::xml::node &deep::xml::node::operator=(const deep::xml::node &other)
{
    deep::xml::node(other).swap(*this);
    return *this;
}

deep::xml::node &deep::xml::node::operator=(deep::xml::node &&other)
{
    deep::xml::node(std::move(other)).swap(*this);
    return *this;
}

void deep::xml::node::swap(deep::xml::node &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

/*** data ***/
node_data::node_data() noexcept
    : has_value_(false)
{
}

node_data::node_data(node_data &&other) noexcept
    : node_data()
{
    *this = std::move(other);
}

node_data::node_data(const node_data &other)
    : node_data()
{
    *this = other;
}

node_data::~node_data()
{
    this->destruct();
}

deep::xml::node_type node_data::get_type() const noexcept
{
    return this->type_;
}

node_data &node_data::operator=(node_data &&other) noexcept
{
    if(other.has_value_)
        this->assign_impl(other.type_, other.get_active_union_member());
    else
        this->destruct();

    return *this;
}

node_data &node_data::operator=(const node_data &other)
{
    if(other.has_value_)
        this->assign_impl(other.type_, other.get_active_union_member());
    else
        this->destruct();

    return *this;
}

void node_data::destruct()
{
    if(!this->has_value_)
        return;

    this->has_value_ = false;

    deep_xml_get_node_function_table(this->type_).destructor_(this->get_union_member(this->type_));
}

void *node_data::get_union_member(deep::xml::node_type other_type) noexcept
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

const void *node_data::get_union_member(deep::xml::node_type other_type) const noexcept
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

void *node_data::get_active_union_member() noexcept
{
    if(!this->has_value_)
        return nullptr;

    return this->get_union_member(this->type_);
}

const void *node_data::get_active_union_member() const noexcept
{
    if(!this->has_value_)
        return nullptr;

    return this->get_union_member(this->type_);
}

void node_data::assign_impl(deep::xml::node_type type, void *value)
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

void node_data::assign_impl(deep::xml::node_type type, const void *value)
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
