#include "deep/xml/namespace_range.hpp"
#include "deep/xml/result_category.hpp"
#include "deep/xml/detail/element_data.hpp"

#include <algorithm>

//namespace {
//
//template <typename T>
//struct range_data_base
//{
//public:
//    //deep::xml::mutable_namespace_range::iterator find_prefix(const std::string &prefix) {
//    //    return std::find_if(get_element_data()->declared_namespaces_.begin(),
//    //                        get_element_data()->declared_namespaces_.end(),
//    //                        [&prefix](const deep::xml::namespace_id &ns) {
//    //                            return ns.get_prefix() == prefix;
//    //                        }
//    //    );
//    //}
//    //
//    //deep::xml::mutable_namespace_range::const_iterator find_prefix(const std::string &prefix) const {
//    //    return std::find_if(get_element_data()->declared_namespaces_.begin(),
//    //                        get_element_data()->declared_namespaces_.end(),
//    //                        [&prefix](const deep::xml::namespace_id &ns) {
//    //                            return ns.get_prefix() == prefix;
//    //                        }
//    //    );
//    //}
//
//private:
//    deep::xml::detail::element_data *get_element_data() noexcept {
//        return static_cast<T *>(this)->element_data_;
//    }
//
//    const deep::xml::detail::element_data *get_element_data() const noexcept {
//        return static_cast<const T *>(this)->element_data_;
//    }
//};
//
//}

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::mutable_namespace_range::data //: range_data_base<deep::xml::mutable_namespace_range::data>
{
    explicit constexpr data(deep::xml::detail::element_data *p) noexcept
        : element_data_(p)
    {
    }

    deep::xml::detail::element_data *element_data_;
};

struct DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::const_namespace_range::data //: range_data_base<deep::xml::const_namespace_range::data>
{
    explicit constexpr data(const deep::xml::detail::element_data *p) noexcept
        : element_data_(p)
    {
    }

    const deep::xml::detail::element_data *element_data_;
};

deep::xml::mutable_namespace_range::mutable_namespace_range(deep::xml::detail::element_data &data) noexcept
    : impl_(deep::xml::mutable_namespace_range::data(&data))
{

}

deep::xml::mutable_namespace_range::mutable_namespace_range(deep::xml::mutable_namespace_range &&) noexcept = default;
deep::xml::mutable_namespace_range::mutable_namespace_range(const deep::xml::mutable_namespace_range &) noexcept = default;
deep::xml::mutable_namespace_range::~mutable_namespace_range() = default;

void deep::xml::mutable_namespace_range::swap(deep::xml::mutable_namespace_range &other) noexcept
{
    using std::swap;
    swap(this->impl_->element_data_, other.impl_->element_data_);
}

deep::xml::mutable_namespace_range::pointer deep::xml::mutable_namespace_range::append(const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    return this->impl_->element_data_->append_namespace(ns, rs);
}

deep::xml::mutable_namespace_range::pointer deep::xml::mutable_namespace_range::prepend(const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    return this->impl_->element_data_->prepend_namespace(ns, rs);
}

deep::xml::mutable_namespace_range::iterator deep::xml::mutable_namespace_range::insert(deep::xml::mutable_namespace_range::const_iterator pos,
                                                                                        const deep::xml::namespace_id &ns,
                                                                                        deep::core::result::stack &rs)
{
    return this->impl_->element_data_->insert_namespace(pos, ns, rs);
}

deep::xml::mutable_namespace_range::iterator deep::xml::mutable_namespace_range::erase(deep::xml::mutable_namespace_range::const_iterator pos, deep::core::result::stack &rs)
{
    return this->impl_->element_data_->erase_namespace(pos, rs);
}

void deep::xml::mutable_namespace_range::remove(const std::string &prefix, deep::core::result::stack &rs)
{
    auto it = this->find(prefix);

    if(it == this->end())
        rs.assign(deep::xml::tree_result_code::namespace_not_found_t(), prefix);
    else
        this->erase(it, rs);
}

std::size_t deep::xml::mutable_namespace_range::size() const noexcept
{
    return this->impl_->element_data_->get_namespace_count();
}

deep::xml::mutable_namespace_range::reference deep::xml::mutable_namespace_range::front()
{
    return *this->begin();
}

deep::xml::mutable_namespace_range::const_reference deep::xml::mutable_namespace_range::front() const
{
    return *this->begin();
}

deep::xml::mutable_namespace_range::reference deep::xml::mutable_namespace_range::back()
{
    auto it = this->end();

    it--;

    return *it;
}

deep::xml::mutable_namespace_range::const_reference deep::xml::mutable_namespace_range::back() const
{
    auto it = this->end();

    it--;

    return *it;
}

deep::xml::mutable_namespace_range::iterator deep::xml::mutable_namespace_range::begin() noexcept
{
    return this->impl_->element_data_->get_namespace_begin();
}

deep::xml::mutable_namespace_range::const_iterator deep::xml::mutable_namespace_range::begin() const noexcept
{
    return this->impl_->element_data_->get_namespace_begin();
}

deep::xml::mutable_namespace_range::const_iterator deep::xml::mutable_namespace_range::cbegin() const noexcept
{
    return this->impl_->element_data_->get_namespace_begin();
}

deep::xml::mutable_namespace_range::reverse_iterator deep::xml::mutable_namespace_range::rbegin() noexcept
{
    return deep::xml::mutable_namespace_range::reverse_iterator(this->impl_->element_data_->get_namespace_end());
}

deep::xml::mutable_namespace_range::const_reverse_iterator deep::xml::mutable_namespace_range::rbegin() const noexcept
{
    return this->crbegin();
}

deep::xml::mutable_namespace_range::const_reverse_iterator deep::xml::mutable_namespace_range::crbegin() const noexcept
{
    return deep::xml::mutable_namespace_range::const_reverse_iterator(this->impl_->element_data_->get_namespace_end());
}

deep::xml::mutable_namespace_range::iterator deep::xml::mutable_namespace_range::end() noexcept
{
    return this->impl_->element_data_->get_namespace_end();
}

deep::xml::mutable_namespace_range::const_iterator deep::xml::mutable_namespace_range::end() const noexcept
{
    return this->impl_->element_data_->get_namespace_end();
}

deep::xml::mutable_namespace_range::const_iterator deep::xml::mutable_namespace_range::cend() const noexcept
{
    return this->impl_->element_data_->get_namespace_end();
}

deep::xml::mutable_namespace_range::reverse_iterator deep::xml::mutable_namespace_range::rend() noexcept
{
    return deep::xml::mutable_namespace_range::reverse_iterator(this->impl_->element_data_->get_namespace_begin());
}

deep::xml::mutable_namespace_range::const_reverse_iterator deep::xml::mutable_namespace_range::rend() const noexcept
{
    return this->crend();
}

deep::xml::mutable_namespace_range::const_reverse_iterator deep::xml::mutable_namespace_range::crend() const noexcept
{
    return deep::xml::mutable_namespace_range::const_reverse_iterator(this->impl_->element_data_->get_namespace_begin());
}

deep::xml::mutable_namespace_range::iterator deep::xml::mutable_namespace_range::find(const std::string &prefix)
{
    return this->impl_->element_data_->find_namespace(prefix);
}

deep::xml::mutable_namespace_range::const_iterator deep::xml::mutable_namespace_range::find(const std::string &prefix) const
{
    return this->impl_->element_data_->find_namespace(prefix);
}

deep::xml::mutable_namespace_range &deep::xml::mutable_namespace_range::operator=(deep::xml::mutable_namespace_range &&) noexcept = default;
deep::xml::mutable_namespace_range &deep::xml::mutable_namespace_range::operator=(const deep::xml::mutable_namespace_range &) noexcept = default;

deep::xml::const_namespace_range::const_namespace_range(const deep::xml::detail::element_data &data) noexcept
    : impl_(deep::xml::const_namespace_range::data(&data))
{
}

deep::xml::const_namespace_range::const_namespace_range(const deep::xml::mutable_namespace_range &other) noexcept
    : impl_(deep::xml::const_namespace_range::data(other.impl_->element_data_))
{
}

std::size_t deep::xml::const_namespace_range::size() const noexcept
{
    return this->impl_->element_data_->get_namespace_count();
}

deep::xml::const_namespace_range::const_namespace_range(deep::xml::const_namespace_range &&) noexcept = default;
deep::xml::const_namespace_range::const_namespace_range(const deep::xml::const_namespace_range &) noexcept = default;
deep::xml::const_namespace_range::~const_namespace_range() = default;

void deep::xml::const_namespace_range::swap(deep::xml::const_namespace_range &other) noexcept
{
    using std::swap;
    swap(this->impl_->element_data_, other.impl_->element_data_);
}

deep::xml::const_namespace_range::const_reference deep::xml::const_namespace_range::front() const
{
    return *this->begin();
}

deep::xml::const_namespace_range::const_reference deep::xml::const_namespace_range::back() const
{
    auto it = this->end();

    it--;

    return *it;
}

deep::xml::const_namespace_range::const_iterator deep::xml::const_namespace_range::begin() const noexcept
{
    return this->impl_->element_data_->get_namespace_begin();
}

deep::xml::const_namespace_range::const_iterator deep::xml::const_namespace_range::cbegin() const noexcept
{
    return this->impl_->element_data_->get_namespace_begin();
}

deep::xml::const_namespace_range::const_reverse_iterator deep::xml::const_namespace_range::rbegin() const noexcept
{
    return this->crbegin();
}

deep::xml::const_namespace_range::const_reverse_iterator deep::xml::const_namespace_range::crbegin() const noexcept
{
    return deep::xml::const_namespace_range::const_reverse_iterator(this->impl_->element_data_->get_namespace_end());
}

deep::xml::const_namespace_range::const_iterator deep::xml::const_namespace_range::end() const noexcept
{
    return this->impl_->element_data_->get_namespace_end();
}

deep::xml::const_namespace_range::const_iterator deep::xml::const_namespace_range::cend() const noexcept
{
    return this->impl_->element_data_->get_namespace_end();
}

deep::xml::const_namespace_range::const_reverse_iterator deep::xml::const_namespace_range::rend() const noexcept
{
    return this->crend();
}

deep::xml::const_namespace_range::const_reverse_iterator deep::xml::const_namespace_range::crend() const noexcept
{
    return deep::xml::const_namespace_range::const_reverse_iterator(this->impl_->element_data_->get_namespace_begin());
}

deep::xml::const_namespace_range::const_iterator deep::xml::const_namespace_range::find(const std::string &prefix) const
{
    return this->impl_->element_data_->find_namespace(prefix);
}

deep::xml::const_namespace_range &deep::xml::const_namespace_range::operator=(deep::xml::const_namespace_range &&) noexcept = default;
deep::xml::const_namespace_range &deep::xml::const_namespace_range::operator=(const deep::xml::const_namespace_range &) noexcept = default;

deep::xml::const_namespace_range &deep::xml::const_namespace_range::operator=(const deep::xml::mutable_namespace_range &other) noexcept
{
    this->impl_->element_data_ = other.impl_->element_data_;
    return *this;
}
