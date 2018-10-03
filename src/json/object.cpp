#include "deep/json/object.hpp"

struct deep::json::object::data
{
    std::map<std::string, deep::core::double_linked_list<deep::json::member>::iterator> member_list_;
    deep::core::double_linked_list<deep::json::member> member_;
};

struct deep::json::object::iterator::data
{
    data() {}
    data(deep::core::double_linked_list<deep::json::member>::iterator it) : it_(it) {}
    deep::core::double_linked_list<deep::json::member>::iterator it_;
};

struct deep::json::object::const_iterator::data
{
    data() {}
    data(deep::core::double_linked_list<deep::json::member>::const_iterator it) : it_(it) {}
    deep::core::double_linked_list<deep::json::member>::const_iterator it_;
};

deep::json::object::object() = default;
deep::json::object::object(deep::json::object &&) = default;
deep::json::object::object(const deep::json::object &other)
{
    for (const auto& member : other) {
        this->add(member);
    }
}

deep::json::object::~object() = default;

void deep::json::object::swap(deep::json::object &other) noexcept
{
    this->impl_->member_.swap(other.impl_->member_);
    this->impl_->member_list_.swap(other.impl_->member_list_);
}

bool deep::json::object::empty() const
{
    return  this->impl_->member_list_.empty();
}

size_t deep::json::object::size() const
{
    return this->impl_->member_list_.size();
}

deep::json::object::iterator deep::json::object::begin() noexcept
{
    return deep::json::object::iterator(this->impl_->member_.begin());
}

deep::json::object::iterator deep::json::object::end() noexcept
{
    return deep::json::object::iterator(this->impl_->member_.end());
}

deep::json::object::const_iterator deep::json::object::begin() const noexcept
{
    return this->cbegin();
}

deep::json::object::const_iterator deep::json::object::end() const noexcept
{
    return this->cend();
}

deep::json::object::const_iterator deep::json::object::cbegin() const noexcept
{
    return deep::json::object::const_iterator(this->impl_->member_.cbegin());
}

deep::json::object::const_iterator deep::json::object::cend() const noexcept
{
    return deep::json::object::const_iterator(this->impl_->member_.end());
}

deep::json::object::reverse_iterator deep::json::object::rbegin() noexcept
{
    return deep::json::object::reverse_iterator(this->end());
}

deep::json::object::reverse_iterator deep::json::object::rend() noexcept
{
    return deep::json::object::reverse_iterator(this->begin());
}

deep::json::object::const_reverse_iterator deep::json::object::rbegin() const noexcept
{
    return this->crbegin();
}

deep::json::object::const_reverse_iterator deep::json::object::rend() const noexcept
{
    return this->crend();
}

deep::json::object::const_reverse_iterator deep::json::object::crbegin() const noexcept
{
    return deep::json::object::const_reverse_iterator(this->cend());
}

deep::json::object::const_reverse_iterator deep::json::object::crend() const noexcept
{
    return deep::json::object::const_reverse_iterator(this->cbegin());
}

void deep::json::object::add(const deep::json::member &memb)
{
    this->impl_->member_list_.insert( {memb.get_name(), this->impl_->member_.insert(this->impl_->member_.end(), memb)} );
}

bool deep::json::object::has_member(const std::string &name) const
{
    return this->find(name) != this->end();
}

bool deep::json::object::has_member(const char* name) const
{
    return this->find(name) != this->end();
}

deep::json::object::iterator deep::json::object::find(const std::string &name)
{
    auto map = this->impl_->member_list_.find(name);

    if (map == this->impl_->member_list_.end())
        return this->end();

    return deep::json::object_iterator(map->second);
}

deep::json::object::iterator deep::json::object::find(const char* name)
{
    auto map = this->impl_->member_list_.find(name);

    if (map == this->impl_->member_list_.end())
        return this->end();

    return deep::json::object_iterator(map->second);
}

deep::json::object::const_iterator deep::json::object::find(const std::string &name) const
{
    auto map = this->impl_->member_list_.find(name);

    if (map == this->impl_->member_list_.end())
        return this->cend();

    return deep::json::object_const_iterator(deep::core::double_linked_list<deep::json::member>::const_iterator(map->second));
}

deep::json::object::const_iterator deep::json::object::find(const char* name) const
{
    auto map = this->impl_->member_list_.find(name);

    if (map == this->impl_->member_list_.end())
        return this->cend();

    return deep::json::object_const_iterator(deep::core::double_linked_list<deep::json::member>::const_iterator(map->second));
}

deep::json::object::reference deep::json::object::at(const std::string &value)
{
    return *this->impl_->member_list_.at(value);
}

deep::json::object::const_reference deep::json::object::at(const std::string &value) const
{
    return *this->impl_->member_list_.at(value);
}

deep::json::object::reference deep::json::object::operator[](const std::string &value)
{
    return *this->impl_->member_list_[value];
}

deep::json::object& deep::json::object::operator=(const deep::json::object &other) = default;
deep::json::object& deep::json::object::operator=(deep::json::object &&other) = default;

/*====================== ITERATOR ========================*/

deep::json::object_iterator::object_iterator() noexcept
{
    this->impl_->it_ = deep::core::double_linked_list<deep::json::member>::iterator();
}

/* explicit */ deep::json::object_iterator::object_iterator(deep::json::object::iterator::data &&obj) noexcept
{
    this->impl_->it_ = std::move(obj.it_);
}

deep::json::object_iterator::object_iterator(deep::json::object_iterator &&) noexcept = default;
deep::json::object_iterator::object_iterator(const deep::json::object_iterator &) noexcept = default;
deep::json::object_iterator::~object_iterator() noexcept = default;

deep::json::object_iterator &deep::json::object_iterator::operator++()
{
    ++this->impl_->it_;
    return *this;
}

deep::json::object_iterator &deep::json::object_iterator::operator--()
{
    --this->impl_->it_;
    return *this;
}

deep::json::object_iterator deep::json::object_iterator::operator++(int)
{
    deep::json::object_iterator it(*this);
    ++(*this);
    return it;
}

deep::json::object_iterator deep::json::object_iterator::operator--(int)
{
    deep::json::object_iterator it(*this);
    --(*this);
    return it;
}

bool deep::json::object_iterator::operator==(const deep::json::object_iterator &other)
{
    return (this->impl_->it_ == other.impl_->it_);
}

bool deep::json::object_iterator::operator!=(const deep::json::object_iterator &other)
{
    return !(*this == other);
}

deep::json::object_iterator::const_reference deep::json::object_iterator::operator*() const
{
    return this->impl_->it_.operator*();
}

deep::json::object_iterator::reference deep::json::object_iterator::operator*()
{
    return this->impl_->it_.operator*();
}

deep::json::object_iterator::const_pointer deep::json::object_iterator::operator->() const
{
    return this->impl_->it_.operator->();
}

deep::json::object_iterator::pointer deep::json::object_iterator::operator->()
{
    return this->impl_->it_.operator->();
}

deep::json::object_iterator& deep::json::object_iterator::operator=(const deep::json::object_iterator &other) = default;
deep::json::object_iterator& deep::json::object_iterator::operator=(deep::json::object_iterator &&other) = default;

/*====================== CONST_ITERATOR ========================*/

deep::json::object_const_iterator::object_const_iterator() noexcept
{
    this->impl_->it_ = deep::core::double_linked_list<deep::json::member>::const_iterator();
}

/* explicit */ deep::json::object_const_iterator::object_const_iterator(deep::json::object_const_iterator::data &&obj) noexcept
{
    this->impl_->it_ = std::move(obj.it_);
}

deep::json::object_const_iterator::object_const_iterator(deep::json::object_const_iterator &&) noexcept = default;
deep::json::object_const_iterator::object_const_iterator(const deep::json::object_const_iterator &) noexcept = default;
deep::json::object_const_iterator::~object_const_iterator() noexcept = default;

deep::json::object_const_iterator &deep::json::object_const_iterator::operator++()
{
    ++this->impl_->it_;
    return *this;
}

deep::json::object_const_iterator &deep::json::object_const_iterator::operator--()
{
    --this->impl_->it_;
    return *this;
}

deep::json::object_const_iterator deep::json::object_const_iterator::operator++(int)
{
    deep::json::object_const_iterator it(*this);
    ++(*this);
    return it;
}

deep::json::object_const_iterator deep::json::object_const_iterator::operator--(int)
{
    deep::json::object_const_iterator it(*this);
    --(*this);
    return it;
}

bool deep::json::object_const_iterator::operator==(const deep::json::object_const_iterator &other)
{
    return (this->impl_->it_ == other.impl_->it_);
}

bool deep::json::object_const_iterator::operator!=(const deep::json::object_const_iterator &other)
{
    return !(*this == other);
}

deep::json::object_const_iterator::reference deep::json::object_const_iterator::operator*() const
{
    return *this->impl_->it_;
}

deep::json::object_const_iterator::pointer deep::json::object_const_iterator::operator->() const
{
    return this->impl_->it_.operator->();
}

deep::json::object_const_iterator& deep::json::object_const_iterator::operator=(const deep::json::object_const_iterator &other) = default;
deep::json::object_const_iterator& deep::json::object_const_iterator::operator=(deep::json::object_const_iterator &&other) = default;
