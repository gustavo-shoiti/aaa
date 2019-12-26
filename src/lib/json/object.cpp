#include "deep/json/object.hpp"
#include "deep/json/null.hpp"
#include "deep/json/value.hpp"
#include "deep/json/detail/object_data.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::object_member::pimpl_allocator_type
{
    struct data_t {
        deep::json::string name_;
        deep::json::value value_;
    };

    template <typename NameType, typename ValueType>
    static std::enable_if_t<
               std::is_constructible<deep::json::string, NameType &&>::value && std::is_constructible<deep::json::value, ValueType &&>::value,
               pimpl_allocator_type::data_t &
           > construct(deep::json::object_member *om, NameType &&n, ValueType &&v) noexcept(std::is_nothrow_constructible<deep::json::string, NameType &&>::value &&
                                                                                     std::is_nothrow_constructible<deep::json::value, ValueType &&>::value)
    {
        auto *p = new (static_cast<void *>(&om->storage_)) pimpl_allocator_type::data_t{std::forward<NameType>(n), std::forward<ValueType>(v)};

        return *p;
    }

    template <typename T>
    static std::enable_if_t<
               std::is_same<deep::core::remove_cvref_t<T>, pimpl_allocator_type::data_t>::value,
               pimpl_allocator_type::data_t &
           > construct(deep::json::object_member *om, T &&t) noexcept(std::is_nothrow_constructible<pimpl_allocator_type::data_t, T &&>::value)
    {
        auto *p = new (static_cast<void *>(&om->storage_)) pimpl_allocator_type::data_t(std::forward<T>(t));

        return *p;
    }

    static void destruct(deep::json::object_member *om) noexcept(std::is_nothrow_destructible<pimpl_allocator_type::data_t>::value) {
        pimpl_allocator_type::get(om).~data_t();
    }

    static pimpl_allocator_type::data_t &get(deep::json::object_member *om) noexcept {
        return *reinterpret_cast<pimpl_allocator_type::data_t *>(&om->storage_);
    }

    static const pimpl_allocator_type::data_t &get(const deep::json::object_member *om) noexcept {
        return *reinterpret_cast<const pimpl_allocator_type::data_t *>(&om->storage_);
    }
};

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::object::range_iterator::pimpl_allocator_type
{
    using private_type = deep::json::object_member *;

    constexpr static auto &get_storage(deep::json::object::range_iterator *r) noexcept {
        return r->impl_;
    }

    constexpr static const auto &get_storage(const deep::json::object::range_iterator *r) noexcept {
        return r->impl_;
    }
};

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::object::range_const_iterator::pimpl_allocator_type
{
    using private_type = const deep::json::object_member *;

    constexpr static auto &get_storage(deep::json::object::range_const_iterator *r) noexcept {
        return r->impl_;
    }

    constexpr static const auto &get_storage(const deep::json::object::range_const_iterator *r) noexcept {
        return r->impl_;
    }
};

namespace {

template <typename NameType, typename ValueType>
deep::json::object_member &json_object_insert_member(deep::json::object *o, NameType &&name, ValueType &&value)
{
    auto &d = deep::core::pimpl::get(o);

    if(d == nullptr)
        d = new deep::json::detail::object_data;

    auto m = d->find_member(name);

    if(m != nullptr)
        return *m;

    auto it = d->members_.insert(d->members_.end(), deep::json::object_member(std::forward<NameType>(name), std::forward<ValueType>(value)));

    d->index_map_[it->get_name()] = d->members_.size() - 1;

    return *it;
}

}

/*** object member ***/
deep::json::object_member::object_member(deep::json::string &&name, deep::json::value &&v)
{
    deep::core::pimpl::construct_on(this, std::move(name), std::move(v));
}

deep::json::object_member::object_member(const deep::json::string &name, deep::json::value &&v)
{
    deep::core::pimpl::construct_on(this, name, std::move(v));
}

deep::json::object_member::object_member(deep::json::string &&name, const deep::json::value &v)
{
    deep::core::pimpl::construct_on(this, std::move(name), v);
}

deep::json::object_member::object_member(const deep::json::string &name, const deep::json::value &v)
{
    deep::core::pimpl::construct_on(this, name, v);
}

deep::json::object_member::object_member(deep::json::object_member &&other) noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::object_member *>(), std::move(deep::core::pimpl::get(&other)))))
{
    deep::core::pimpl::construct_on(this, std::move(deep::core::pimpl::get(&other)));
}

deep::json::object_member::object_member(const deep::json::object_member &other)
{
    deep::core::pimpl::construct_on(this, deep::core::pimpl::get(&other));
}

deep::json::object_member::~object_member()
{
    deep::core::pimpl::destruct_on(this);
}

const deep::json::string &deep::json::object_member::get_name() const noexcept
{
    return deep::core::pimpl::get(this).name_;
}

deep::json::value &deep::json::object_member::get_value() & noexcept
{
    return deep::core::pimpl::get(this).value_;
}

deep::json::value &&deep::json::object_member::get_value() && noexcept
{
    return std::move(deep::core::pimpl::get(this).value_);
}

const deep::json::value &deep::json::object_member::get_value() const &noexcept
{
    return deep::core::pimpl::get(this).value_;
}

const deep::json::value &&deep::json::object_member::get_value() const && noexcept
{
    return std::move(deep::core::pimpl::get(this).value_);
}

void deep::json::object_member::set_value(deep::json::value &&v)
{
    deep::core::pimpl::get(this).value_ = std::move(v);
}

void deep::json::object_member::set_value(const deep::json::value &v)
{
    deep::core::pimpl::get(this).value_ = v;
}

deep::json::object_member &deep::json::object_member::operator=(deep::json::object_member &&other) noexcept(noexcept(deep::core::pimpl::get(std::declval<deep::json::object_member *>()) = std::move(deep::core::pimpl::get(&other))))
{
    deep::core::pimpl::get(this) = std::move(deep::core::pimpl::get(&other));
    return *this;
}

deep::json::object_member &deep::json::object_member::operator=(const deep::json::object_member &other)
{
    deep::core::pimpl::get(this) = deep::core::pimpl::get(&other);
    return *this;
}

/*** object ***/
deep::json::object::object() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::object *>(), nullptr)))
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::json::object::object(std::initializer_list<deep::json::object_member> ilist)
    : object()
{
    for(auto &m : ilist)
        this->set_value(m.get_name(), m.get_value());
}

deep::json::object::object(deep::json::object &&other) noexcept
    : object()
{
    this->swap(other);
}

deep::json::object::object(const deep::json::object &other)
    : object()
{
    auto &other_d = deep::core::pimpl::get(&other);

    if(other_d != nullptr)
        deep::core::pimpl::get(this) = new deep::json::detail::object_data(*other_d);
}

deep::json::object::~object()
{
    {
        auto &d = deep::core::pimpl::get(this);

        if(d != nullptr) {
            delete d.get();
            d = nullptr;
        }
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::json::object::swap(deep::json::object &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

void deep::json::object::clear() noexcept
{
    auto &d = deep::core::pimpl::get(this);

    if(d != nullptr) {
        d->index_map_.clear();
        d->members_.clear();
    }
}

bool deep::json::object::is_empty() const noexcept
{
    auto &d = deep::core::pimpl::get(this);

    return d == nullptr || d->members_.empty();
}

std::size_t deep::json::object::get_size() const noexcept
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        return 0;

    return d->members_.size();
}

bool deep::json::object::contains(const deep::json::string &name) const
{
    auto &d = deep::core::pimpl::get(this);

    return d != nullptr && d->find_member(name) != nullptr;
}

deep::json::value deep::json::object::get_value(const deep::json::string &name) const
{
    auto &d = deep::core::pimpl::get(this);

    if(d == nullptr)
        return deep::json::null();

    auto m = d->find_member(name);

    if(m == nullptr)
        return deep::json::null();

    return m->get_value();
}

void deep::json::object::set_value(deep::json::string &&name, deep::json::value &&v)
{
    json_object_insert_member(this, std::move(name), std::move(v));
}

void deep::json::object::set_value(deep::json::string &&name, const deep::json::value &v)
{
    json_object_insert_member(this, std::move(name), v);
}

void deep::json::object::set_value(const deep::json::string &name, deep::json::value &&v)
{
    json_object_insert_member(this, name, std::move(v));
}

void deep::json::object::set_value(const deep::json::string &name, const deep::json::value &v)
{
    json_object_insert_member(this, name, v);
}

deep::json::object &deep::json::object::operator=(deep::json::object &&other) noexcept
{
    deep::json::object(std::move(other)).swap(*this);
    return *this;
}

deep::json::object &deep::json::object::operator=(const deep::json::object &other)
{
    deep::json::object(other).swap(*this);
    return *this;
}

deep::json::value &deep::json::object::operator[](deep::json::string &&name) &
{
    return json_object_insert_member(this, std::move(name), deep::json::null()).get_value();
}

deep::json::value &deep::json::object::operator[](const deep::json::string &name) &
{
    return json_object_insert_member(this, name, deep::json::null()).get_value();
}

deep::json::value &&deep::json::object::operator[](deep::json::string &&name) &&
{
    return std::move(json_object_insert_member(this, std::move(name), deep::json::null()).get_value());
}

deep::json::value &&deep::json::object::operator[](const deep::json::string &name) &&
{
    return std::move(json_object_insert_member(this, name, deep::json::null()).get_value());
}

deep::json::object::range_iterator deep::json::begin(deep::json::object &o) noexcept
{
    deep::json::object::range_iterator it;

    if(!o.is_empty())
        deep::core::pimpl::get(&it) = deep::core::pimpl::get(&o)->members_.data();

    return it;
}

deep::json::object::range_iterator deep::json::end(deep::json::object &o) noexcept
{
    deep::json::object::range_iterator it;

    if(!o.is_empty())
        deep::core::pimpl::get(&it) = deep::core::pimpl::get(&o)->members_.data() + deep::core::pimpl::get(&o)->members_.size();

    return it;
}

deep::json::object::range_const_iterator deep::json::begin(const deep::json::object &o) noexcept
{
    deep::json::object::range_const_iterator it;

    if(!o.is_empty())
        deep::core::pimpl::get(&it) = deep::core::pimpl::get(&o)->members_.data();

    return it;
}

deep::json::object::range_const_iterator deep::json::end(const deep::json::object &o) noexcept
{
    deep::json::object::range_const_iterator it;

    if(!o.is_empty())
        deep::core::pimpl::get(&it) = deep::core::pimpl::get(&o)->members_.data() + deep::core::pimpl::get(&o)->members_.size();

    return it;
}

/*** iterators ***/
deep::json::object::range_iterator::range_iterator() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::object::range_iterator *>(), nullptr)))
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::json::object::range_iterator::range_iterator(deep::json::object::range_iterator &&other) noexcept
    : range_iterator()
{
    this->swap(other);
}

deep::json::object::range_iterator::range_iterator(const deep::json::object::range_iterator &other)
{
    deep::core::pimpl::construct_on(this, deep::core::pimpl::get(&other));
}

deep::json::object::range_iterator::~range_iterator()
{
    deep::core::pimpl::destruct_on(this);
}

void deep::json::object::range_iterator::swap(deep::json::object::range_iterator &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::json::object_member &deep::json::object::range_iterator::operator*()
{
    return *deep::core::pimpl::get(this);
}

const deep::json::object_member &deep::json::object::range_iterator::operator*() const
{
    return *deep::core::pimpl::get(this);
}

deep::json::object::range_iterator &deep::json::object::range_iterator::operator++()
{
    ++deep::core::pimpl::get(this);
    return *this;
}

bool deep::json::object::range_iterator::operator==(const deep::json::object::range_iterator &other) const noexcept
{
    return deep::core::pimpl::get(this) == deep::core::pimpl::get(&other);
}

bool deep::json::object::range_iterator::operator==(const deep::json::object::range_const_iterator &other) const noexcept
{
    return deep::core::pimpl::get(this) == deep::core::pimpl::get(&other);
}

bool deep::json::object::range_iterator::operator!=(const deep::json::object::range_iterator &other) const noexcept
{
    return deep::core::pimpl::get(this) != deep::core::pimpl::get(&other);
}

bool deep::json::object::range_iterator::operator!=(const deep::json::object::range_const_iterator &other) const noexcept
{
    return deep::core::pimpl::get(this) != deep::core::pimpl::get(&other);
}

deep::json::object::range_iterator &deep::json::object::range_iterator::operator=(deep::json::object::range_iterator &&other) noexcept
{
    deep::json::object::range_iterator(std::move(other)).swap(*this);
    return *this;
}

deep::json::object::range_iterator &deep::json::object::range_iterator::operator=(const deep::json::object::range_iterator &other)
{
    deep::json::object::range_iterator(other).swap(*this);
    return *this;
}

/*** const_iterator ***/
deep::json::object::range_const_iterator::range_const_iterator() noexcept(noexcept(deep::core::pimpl::construct_on(std::declval<deep::json::object::range_const_iterator *>(), nullptr)))
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::json::object::range_const_iterator::range_const_iterator(deep::json::object::range_const_iterator &&other) noexcept
    : range_const_iterator()
{
    this->swap(other);
}

deep::json::object::range_const_iterator::range_const_iterator(const deep::json::object::range_const_iterator &other)
{
    deep::core::pimpl::construct_on(this, deep::core::pimpl::get(&other));
}

deep::json::object::range_const_iterator::range_const_iterator(const deep::json::object::range_iterator &other)
{
    deep::core::pimpl::construct_on(this, deep::core::pimpl::get(&other));
}

deep::json::object::range_const_iterator::~range_const_iterator()
{
    deep::core::pimpl::destruct_on(this);
}

void deep::json::object::range_const_iterator::swap(deep::json::object::range_const_iterator &other) noexcept
{
    using std::swap;

    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

const deep::json::object_member &deep::json::object::range_const_iterator::operator*() const
{
    return *deep::core::pimpl::get(this);
}

deep::json::object::range_const_iterator &deep::json::object::range_const_iterator::operator++()
{
    ++deep::core::pimpl::get(this);
    return *this;
}

bool deep::json::object::range_const_iterator::operator==(const deep::json::object::range_const_iterator &other) const noexcept
{
    return deep::core::pimpl::get(this) == deep::core::pimpl::get(&other);
}

bool deep::json::object::range_const_iterator::operator==(const deep::json::object::range_iterator &other) const noexcept
{
    return deep::core::pimpl::get(this) == deep::core::pimpl::get(&other);
}

bool deep::json::object::range_const_iterator::operator!=(const deep::json::object::range_const_iterator &other) const noexcept
{
    return deep::core::pimpl::get(this) != deep::core::pimpl::get(&other);
}

bool deep::json::object::range_const_iterator::operator!=(const deep::json::object::range_iterator &other) const noexcept
{
    return deep::core::pimpl::get(this) != deep::core::pimpl::get(&other);
}

deep::json::object::range_const_iterator &deep::json::object::range_const_iterator::operator=(deep::json::object::range_const_iterator &&other) noexcept
{
    deep::json::object::range_const_iterator(std::move(other)).swap(*this);
    return *this;
}

deep::json::object::range_const_iterator &deep::json::object::range_const_iterator::operator=(const deep::json::object::range_const_iterator &other)
{
    deep::json::object::range_const_iterator(other).swap(*this);
    return *this;
}
