#include "deep/json/object.hpp"
#include "deep/json/detail/object_impl.hpp"

#include "deep/core/show_message_and_exit.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::object::member::impl
{
    impl(deep::core::string_view name) : name_(name) {}
    impl(deep::core::string_view name, deep::json::value &&val) : name_(name), value_(std::move(val)) {}
    impl(deep::core::string_view name, const deep::json::value &val) : name_(name), value_(val) {}
    impl(const impl &) = default;
    ~impl() = default;

    impl &operator=(const impl &) = default;

    const std::string name_;
    deep::json::value value_;
};

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::object::iterator::impl
{
    deep::core::double_linked_list<deep::json::object::member>::iterator real_iterator_;
};

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::object::const_iterator::impl
{
    deep::core::double_linked_list<deep::json::object::member>::const_iterator real_iterator_;
};

deep::json::object::object() noexcept = default;
deep::json::object::object(deep::json::object &&) noexcept = default;

deep::json::object::object(const deep::json::object &other)
    : object()
{
    if(other.impl_ != nullptr)
        this->impl_.emplace(*other.impl_);
}

deep::json::object::object(std::initializer_list<deep::json::object::value_type> il)
    : object()
{
    for(auto &m : il)
        this->append(m);
}

deep::json::object::~object() = default;

deep::json::object::iterator deep::json::object::begin() noexcept
{
    deep::json::object::iterator it;

    if(this->impl_ != nullptr)
        it.impl_->real_iterator_ = this->impl_->begin();

    return it;
}

deep::json::object::const_iterator deep::json::object::begin() const noexcept
{
    return this->cbegin();
}

deep::json::object::const_iterator deep::json::object::cbegin() const noexcept
{
    deep::json::object::const_iterator it;

    if(this->impl_ != nullptr)
        it.impl_->real_iterator_ = this->impl_->cbegin();

    return it;
}

deep::json::object::iterator deep::json::object::end() noexcept
{
    deep::json::object::iterator it;

    if(this->impl_ != nullptr)
        it.impl_->real_iterator_ = this->impl_->end();

    return it;
}

deep::json::object::const_iterator deep::json::object::end() const noexcept
{
    return this->cend();
}

deep::json::object::const_iterator deep::json::object::cend() const noexcept
{
    deep::json::object::const_iterator it;

    if(this->impl_ != nullptr)
        it.impl_->real_iterator_ = this->impl_->cend();

    return it;
}

deep::json::object::reverse_iterator deep::json::object::rbegin() noexcept
{
    return deep::json::object::reverse_iterator(this->end());
}

deep::json::object::const_reverse_iterator deep::json::object::rbegin() const noexcept
{
    return deep::json::object::const_reverse_iterator(this->end());
}

deep::json::object::const_reverse_iterator deep::json::object::crbegin() const noexcept
{
    return deep::json::object::const_reverse_iterator(this->cend());
}

deep::json::object::reverse_iterator deep::json::object::rend() noexcept
{
    return deep::json::object::reverse_iterator(this->begin());
}

deep::json::object::const_reverse_iterator deep::json::object::rend() const noexcept
{
    return deep::json::object::const_reverse_iterator(this->begin());
}

deep::json::object::const_reverse_iterator deep::json::object::crend() const noexcept
{
    return deep::json::object::const_reverse_iterator(this->cbegin());
}

void deep::json::object::swap(deep::json::object &other) noexcept
{
    using std::swap;

    swap(this->impl_, other.impl_);
}

deep::json::value &deep::json::object::at(deep::core::string_view name)
{
    auto it = this->find(name);

    if(it != this->end())
        return it->impl_->value_;

    deep::core::show_message_and_exit(1, "%s: element not found", __func__);
}

const deep::json::value &deep::json::object::at(deep::core::string_view name) const
{
    auto it = this->find(name);

    if(it != this->end())
        return it->impl_->value_;

    deep::core::show_message_and_exit(1, "%s: element not found", __func__);
}

deep::json::object::iterator deep::json::object::find(deep::core::string_view name)
{
    deep::json::object::iterator it;

    if(this->impl_ != nullptr)
        it.impl_->real_iterator_ = this->impl_->find(name);

    return it;
}

deep::json::object::const_iterator deep::json::object::find(deep::core::string_view name) const
{
    deep::json::object::const_iterator it;

    if(this->impl_ != nullptr)
        it.impl_->real_iterator_ = this->impl_->find(name);

    return it;
}

bool deep::json::object::empty() const noexcept
{
    return this->size() == 0;
}

bool deep::json::object::contains(deep::core::string_view name) const
{
    return this->find(name) != this->end();
}

std::size_t deep::json::object::size() const noexcept
{
    if(this->impl_ != nullptr)
        return this->impl_->size();

    return 0;
}

void deep::json::object::clear()
{
    if(this->impl_ != nullptr)
        this->impl_->clear();
}

void deep::json::object::append(const deep::json::object::value_type &v)
{
    if(this->impl_ == nullptr)
        this->impl_.emplace();

    this->impl_->append(v.get_name(), v.get_value());
}

void deep::json::object::append(deep::core::string_view name, deep::json::value &&val)
{
    if(this->impl_ == nullptr)
        this->impl_.emplace();

    this->impl_->append(name, std::move(val));
}

void deep::json::object::append(deep::core::string_view name, const deep::json::value &val)
{
    if(this->impl_ == nullptr)
        this->impl_.emplace();

    this->impl_->append(name, val);
}

void deep::json::object::erase(deep::core::string_view name)
{
    if(this->impl_ != nullptr)
        this->impl_->erase(name);
}

deep::json::object &deep::json::object::operator=(deep::json::object &&) noexcept = default;

deep::json::object &deep::json::object::operator=(const deep::json::object &other)
{
    deep::json::object tmp(other);
    this->swap(tmp);
    return *this;
}

deep::json::object &deep::json::object::operator=(std::initializer_list<deep::json::object::value_type> il)
{
    deep::json::object tmp(il);
    this->swap(tmp);
    return *this;
}

deep::json::value &deep::json::object::operator[](deep::core::string_view str)
{
    auto it = this->find(str);

    if(it == this->end()) {
        if(this->impl_ == nullptr)
            this->impl_.emplace();

        it.impl_->real_iterator_ = this->impl_->append(str, deep::json::value());
    }

    return it->impl_->value_;
}

/*** object member ***/
deep::json::object::member::member(deep::core::string_view str)
    : impl_(deep::core::in_place_t{}, str)
{
}

deep::json::object::member::member(deep::core::string_view str, deep::json::value &&val)
    : impl_(deep::core::in_place_t{}, str, std::move(val))
{
}

deep::json::object::member::member(deep::core::string_view str, const deep::json::value &val)
    : impl_(deep::core::in_place_t{}, str, val)
{
}

deep::json::object::member::member(const deep::json::object::member &other)
    : impl_(deep::core::in_place_t{}, *other.impl_)
{
}

deep::json::object::member::~member() = default;

std::string deep::json::object::member::get_name() const
{
    return this->impl_->name_;
}

deep::json::value deep::json::object::member::get_value() const
{
    return this->impl_->value_;
}

void deep::json::object::member::set_value(deep::json::value &&val)
{
    this->impl_->value_ = std::move(val);
}

void deep::json::object::member::set_value(const deep::json::value &val)
{
    this->impl_->value_ = val;
}

/*** iterator ***/
deep::json::object::iterator::iterator() noexcept
    : impl_(deep::core::in_place_t{})
{
}

deep::json::object::iterator::iterator(deep::json::object::iterator &&other) noexcept
    : impl_(deep::core::in_place_t{}, std::move(*other.impl_))
{
}

deep::json::object::iterator::iterator(const deep::json::object::iterator &other) noexcept
    : impl_(deep::core::in_place_t{}, *other.impl_)
{
}

deep::json::object::iterator::~iterator() noexcept = default;

deep::json::object::iterator::const_reference deep::json::object::iterator::operator*() const
{
    return this->impl_->real_iterator_.operator*();
}

deep::json::object::iterator::reference deep::json::object::iterator::operator*()
{
    return this->impl_->real_iterator_.operator*();
}

deep::json::object::iterator::const_pointer deep::json::object::iterator::operator->() const
{
    return this->impl_->real_iterator_.operator->();
}

deep::json::object::iterator::pointer deep::json::object::iterator::operator->()
{
    return this->impl_->real_iterator_.operator->();
}

deep::json::object::iterator &deep::json::object::iterator::operator++()
{
    ++this->impl_->real_iterator_;
    return *this;
}

deep::json::object::iterator &deep::json::object::iterator::operator--()
{
    --this->impl_->real_iterator_;
    return *this;
}

deep::json::object::iterator deep::json::object::iterator::operator++(int)
{
    deep::json::object::iterator it(*this);
    ++(*this);
    return it;
}

deep::json::object::iterator deep::json::object::iterator::operator--(int)
{
    deep::json::object::iterator it(*this);
    --(*this);
    return it;
}

bool deep::json::object::iterator::operator==(const deep::json::object::iterator &other) const noexcept

{
    return this->impl_->real_iterator_ == other.impl_->real_iterator_;
}

bool deep::json::object::iterator::operator!=(const deep::json::object::iterator &other) const noexcept
{
    return !(*this == other);
}

deep::json::object::iterator &deep::json::object::iterator::operator=(deep::json::object::iterator &&other) noexcept
{
    *this->impl_ = std::move(*other.impl_);
    return *this;
}

deep::json::object::iterator &deep::json::object::iterator::operator=(const deep::json::object::iterator &other) noexcept
{
    *this->impl_ = *other.impl_;
    return *this;
}

/*** const iterator ***/
deep::json::object::const_iterator::const_iterator() noexcept
    : impl_(deep::core::in_place_t{})
{
}

deep::json::object::const_iterator::const_iterator(deep::json::object::const_iterator &&other) noexcept
    : impl_(deep::core::in_place_t{}, std::move(*other.impl_))
{
}

deep::json::object::const_iterator::const_iterator(const deep::json::object::const_iterator &other) noexcept
    : impl_(deep::core::in_place_t{}, *other.impl_)
{
}

deep::json::object::const_iterator::const_iterator(const deep::json::object::iterator &other) noexcept
    : const_iterator()
{
    this->impl_->real_iterator_ = other.impl_->real_iterator_;
}

deep::json::object::const_iterator::~const_iterator() noexcept = default;

deep::json::object::const_iterator::const_reference deep::json::object::const_iterator::operator*() const
{
    return this->impl_->real_iterator_.operator*();
}

deep::json::object::const_iterator::const_pointer deep::json::object::const_iterator::operator->() const
{
    return this->impl_->real_iterator_.operator->();
}

deep::json::object::const_iterator &deep::json::object::const_iterator::operator++()
{
    ++this->impl_->real_iterator_;
    return *this;
}

deep::json::object::const_iterator &deep::json::object::const_iterator::operator--()
{
    --this->impl_->real_iterator_;
    return *this;
}

deep::json::object::const_iterator deep::json::object::const_iterator::operator++(int)
{
    deep::json::object::const_iterator it(*this);
    ++(*this);
    return it;
}

deep::json::object::const_iterator deep::json::object::const_iterator::operator--(int)
{
    deep::json::object::const_iterator it(*this);
    --(*this);
    return it;
}

bool deep::json::object::const_iterator::operator==(const deep::json::object::const_iterator &other) const noexcept

{
    return this->impl_->real_iterator_ == other.impl_->real_iterator_;
}

bool deep::json::object::const_iterator::operator!=(const deep::json::object::const_iterator &other) const noexcept
{
    return !(*this == other);
}

deep::json::object::const_iterator &deep::json::object::const_iterator::operator=(deep::json::object::const_iterator &&other) noexcept
{
    *this->impl_ = std::move(*other.impl_);
    return *this;
}

deep::json::object::const_iterator &deep::json::object::const_iterator::operator=(const deep::json::object::const_iterator &other) noexcept
{
    *this->impl_ = *other.impl_;
    return *this;
}

deep::json::object::const_iterator &deep::json::object::const_iterator::operator=(const deep::json::object::iterator &other) noexcept
{
    this->impl_->real_iterator_ = other.impl_->real_iterator_;
    return *this;
}

//struct deep::json::object::data
//{
//    std::map<std::string, deep::core::double_linked_list<deep::json::member>::iterator> member_list_;
//    deep::core::double_linked_list<deep::json::member> member_;
//};
//
//struct deep::json::object::iterator::data
//{
//    data() {}
//    data(deep::core::double_linked_list<deep::json::member>::iterator it) : it_(it) {}
//    deep::core::double_linked_list<deep::json::member>::iterator it_;
//};
//
//struct deep::json::object::const_iterator::data
//{
//    data() {}
//    data(deep::core::double_linked_list<deep::json::member>::const_iterator it) : it_(it) {}
//    deep::core::double_linked_list<deep::json::member>::const_iterator it_;
//};
//
//deep::json::object::object() = default;
//deep::json::object::object(deep::json::object &&) = default;
//deep::json::object::object(const deep::json::object &other)
//{
//    for (const auto& member : other) {
//        this->add(member);
//    }
//}
//
//deep::json::object::~object() = default;
//
//void deep::json::object::swap(deep::json::object &other) noexcept
//{
//    this->impl_->member_.swap(other.impl_->member_);
//    this->impl_->member_list_.swap(other.impl_->member_list_);
//}
//
//bool deep::json::object::empty() const
//{
//    return  this->impl_->member_list_.empty();
//}
//
//size_t deep::json::object::size() const
//{
//    return this->impl_->member_list_.size();
//}
//
//deep::json::object::iterator deep::json::object::begin() noexcept
//{
//    return deep::json::object::iterator(this->impl_->member_.begin());
//}
//
//deep::json::object::iterator deep::json::object::end() noexcept
//{
//    return deep::json::object::iterator(this->impl_->member_.end());
//}
//
//deep::json::object::const_iterator deep::json::object::begin() const noexcept
//{
//    return this->cbegin();
//}
//
//deep::json::object::const_iterator deep::json::object::end() const noexcept
//{
//    return this->cend();
//}
//
//deep::json::object::const_iterator deep::json::object::cbegin() const noexcept
//{
//    return deep::json::object::const_iterator(this->impl_->member_.cbegin());
//}
//
//deep::json::object::const_iterator deep::json::object::cend() const noexcept
//{
//    return deep::json::object::const_iterator(this->impl_->member_.end());
//}
//
//deep::json::object::reverse_iterator deep::json::object::rbegin() noexcept
//{
//    return deep::json::object::reverse_iterator(this->end());
//}
//
//deep::json::object::reverse_iterator deep::json::object::rend() noexcept
//{
//    return deep::json::object::reverse_iterator(this->begin());
//}
//
//deep::json::object::const_reverse_iterator deep::json::object::rbegin() const noexcept
//{
//    return this->crbegin();
//}
//
//deep::json::object::const_reverse_iterator deep::json::object::rend() const noexcept
//{
//    return this->crend();
//}
//
//deep::json::object::const_reverse_iterator deep::json::object::crbegin() const noexcept
//{
//    return deep::json::object::const_reverse_iterator(this->cend());
//}
//
//deep::json::object::const_reverse_iterator deep::json::object::crend() const noexcept
//{
//    return deep::json::object::const_reverse_iterator(this->cbegin());
//}
//
//void deep::json::object::add(const deep::json::member &memb)
//{
//    this->impl_->member_list_.insert( {memb.get_name(), this->impl_->member_.insert(this->impl_->member_.end(), memb)} );
//}
//
//bool deep::json::object::has_member(const std::string &name) const
//{
//    return this->find(name) != this->end();
//}
//
//bool deep::json::object::has_member(const char* name) const
//{
//    return this->find(name) != this->end();
//}
//
//deep::json::object::iterator deep::json::object::find(const std::string &name)
//{
//    auto map = this->impl_->member_list_.find(name);
//
//    if (map == this->impl_->member_list_.end())
//        return this->end();
//
//    return deep::json::object_iterator(map->second);
//}
//
//deep::json::object::iterator deep::json::object::find(const char* name)
//{
//    auto map = this->impl_->member_list_.find(name);
//
//    if (map == this->impl_->member_list_.end())
//        return this->end();
//
//    return deep::json::object_iterator(map->second);
//}
//
//deep::json::object::const_iterator deep::json::object::find(const std::string &name) const
//{
//    auto map = this->impl_->member_list_.find(name);
//
//    if (map == this->impl_->member_list_.end())
//        return this->cend();
//
//    return deep::json::object_const_iterator(deep::core::double_linked_list<deep::json::member>::const_iterator(map->second));
//}
//
//deep::json::object::const_iterator deep::json::object::find(const char* name) const
//{
//    auto map = this->impl_->member_list_.find(name);
//
//    if (map == this->impl_->member_list_.end())
//        return this->cend();
//
//    return deep::json::object_const_iterator(deep::core::double_linked_list<deep::json::member>::const_iterator(map->second));
//}
//
//deep::json::object::reference deep::json::object::at(const std::string &value)
//{
//    return *this->impl_->member_list_.at(value);
//}
//
//deep::json::object::const_reference deep::json::object::at(const std::string &value) const
//{
//    return *this->impl_->member_list_.at(value);
//}
//
//deep::json::object::reference deep::json::object::operator[](const std::string &value)
//{
//    return *this->impl_->member_list_[value];
//}
//
//deep::json::object& deep::json::object::operator=(const deep::json::object &other) = default;
//deep::json::object& deep::json::object::operator=(deep::json::object &&other) = default;
//
///*====================== ITERATOR ========================*/
//
//deep::json::object_iterator::object_iterator() noexcept
//{
//    this->impl_->it_ = deep::core::double_linked_list<deep::json::member>::iterator();
//}
//
///* explicit */ deep::json::object_iterator::object_iterator(deep::json::object::iterator::data &&obj) noexcept
//{
//    this->impl_->it_ = std::move(obj.it_);
//}
//
//deep::json::object_iterator::object_iterator(deep::json::object_iterator &&) noexcept = default;
//deep::json::object_iterator::object_iterator(const deep::json::object_iterator &) noexcept = default;
//deep::json::object_iterator::~object_iterator() noexcept = default;
//
//deep::json::object_iterator &deep::json::object_iterator::operator++()
//{
//    ++this->impl_->it_;
//    return *this;
//}
//
//deep::json::object_iterator &deep::json::object_iterator::operator--()
//{
//    --this->impl_->it_;
//    return *this;
//}
//
//deep::json::object_iterator deep::json::object_iterator::operator++(int)
//{
//    deep::json::object_iterator it(*this);
//    ++(*this);
//    return it;
//}
//
//deep::json::object_iterator deep::json::object_iterator::operator--(int)
//{
//    deep::json::object_iterator it(*this);
//    --(*this);
//    return it;
//}
//
//bool deep::json::object_iterator::operator==(const deep::json::object_iterator &other)
//{
//    return (this->impl_->it_ == other.impl_->it_);
//}
//
//bool deep::json::object_iterator::operator!=(const deep::json::object_iterator &other)
//{
//    return !(*this == other);
//}
//
//deep::json::object_iterator::const_reference deep::json::object_iterator::operator*() const
//{
//    return this->impl_->it_.operator*();
//}
//
//deep::json::object_iterator::reference deep::json::object_iterator::operator*()
//{
//    return this->impl_->it_.operator*();
//}
//
//deep::json::object_iterator::const_pointer deep::json::object_iterator::operator->() const
//{
//    return this->impl_->it_.operator->();
//}
//
//deep::json::object_iterator::pointer deep::json::object_iterator::operator->()
//{
//    return this->impl_->it_.operator->();
//}
//
//deep::json::object_iterator& deep::json::object_iterator::operator=(const deep::json::object_iterator &other) = default;
//deep::json::object_iterator& deep::json::object_iterator::operator=(deep::json::object_iterator &&other) = default;
//
///*====================== CONST_ITERATOR ========================*/
//
//deep::json::object_const_iterator::object_const_iterator() noexcept
//{
//    this->impl_->it_ = deep::core::double_linked_list<deep::json::member>::const_iterator();
//}
//
///* explicit */ deep::json::object_const_iterator::object_const_iterator(deep::json::object_const_iterator::data &&obj) noexcept
//{
//    this->impl_->it_ = std::move(obj.it_);
//}
//
//deep::json::object_const_iterator::object_const_iterator(deep::json::object_const_iterator &&) noexcept = default;
//deep::json::object_const_iterator::object_const_iterator(const deep::json::object_const_iterator &) noexcept = default;
//deep::json::object_const_iterator::~object_const_iterator() noexcept = default;
//
//deep::json::object_const_iterator &deep::json::object_const_iterator::operator++()
//{
//    ++this->impl_->it_;
//    return *this;
//}
//
//deep::json::object_const_iterator &deep::json::object_const_iterator::operator--()
//{
//    --this->impl_->it_;
//    return *this;
//}
//
//deep::json::object_const_iterator deep::json::object_const_iterator::operator++(int)
//{
//    deep::json::object_const_iterator it(*this);
//    ++(*this);
//    return it;
//}
//
//deep::json::object_const_iterator deep::json::object_const_iterator::operator--(int)
//{
//    deep::json::object_const_iterator it(*this);
//    --(*this);
//    return it;
//}
//
//bool deep::json::object_const_iterator::operator==(const deep::json::object_const_iterator &other)
//{
//    return (this->impl_->it_ == other.impl_->it_);
//}
//
//bool deep::json::object_const_iterator::operator!=(const deep::json::object_const_iterator &other)
//{
//    return !(*this == other);
//}
//
//deep::json::object_const_iterator::reference deep::json::object_const_iterator::operator*() const
//{
//    return *this->impl_->it_;
//}
//
//deep::json::object_const_iterator::pointer deep::json::object_const_iterator::operator->() const
//{
//    return this->impl_->it_.operator->();
//}
//
//deep::json::object_const_iterator& deep::json::object_const_iterator::operator=(const deep::json::object_const_iterator &other) = default;
//deep::json::object_const_iterator& deep::json::object_const_iterator::operator=(deep::json::object_const_iterator &&other) = default;
