#ifndef DEEP_CORE_RESULT_RANGE_HPP_INCLUDED
#define DEEP_CORE_RESULT_RANGE_HPP_INCLUDED

#include "deep/core/static_storage.hpp"
#include "deep/core/optional.hpp"

#include <iterator>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result {

template <typename T> class range;

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_TEMPLATECLASS range_node
{
    explicit range_node(T &&value)
        : value_(std::move(value)),
          next_(nullptr)
    {
    }

    explicit range_node(const T &value)
        : value_(value),
          next_(nullptr)
    {
    }

    range_node(range_node<T> &&other)
        : value_(std::move(other.value_)),
          next_(other.next_)
    {
        other.next_ = nullptr;
    }

    range_node(const range_node<T> &other)
        : value_(other.value_),
          next_(other.next_)
    {
    }

    range_node &operator=(range_node &&other) noexcept {
        this->value_ = std::move(other.value_);
        this->next_ = other.next_;
        other.next_ = nullptr;
        return *this;
    }

    range_node &operator=(const range_node &other) noexcept {
        this->value_ = other.value_;
        this->next_ = other.next_;
        return *this;
    }

    T value_;
    range_node<T> * next_;
};

template <typename T>
range_node<T> * copy_iterator(const range_node<T> &other)
{
    range_node<T> * node = new (std::nothrow) range_node<T>(other);
    if(node == nullptr)
        return nullptr;

    return node;
}

template <typename T>
class DEEPBASE_CORE_VISIBILITY_TEMPLATECLASS range_iterator
{
public:
    using node                      = range_node<T>;
    using iterator_category         = std::forward_iterator_tag;
    using value_type                = T;
    using difference_type           = std::ptrdiff_t;
    using pointer                   = value_type *;
    using reference                 = value_type &;

    range_iterator() noexcept
        : node_(nullptr)
    {
    }

    range_iterator(range_iterator &&other) noexcept
        : node_(other.node_)
    {
        other.node_ = nullptr;
    }

    range_iterator(const range_iterator &other) noexcept
        : node_(nullptr)
    {
        if(other.node_ != nullptr)
            this->node_ = copy_iterator<T>(*other.node_);
    }

    ~range_iterator()
    {
    }

    reference operator*() const noexcept {
        return this->node_->value_;
    }

    range_iterator<T> &operator++() noexcept {
        this->node_ = this->node_->next_;
        return *this;
    }

    range_iterator<T> operator++(int) noexcept {
        range_iterator<T> it(this->node_);
        ++it;
        return it;
    }

    pointer operator->() noexcept {
        return &this->node_->value_;
    }

    bool operator==(const range_iterator it) const noexcept {
        return this->node_ == it.node_;
    }

    bool operator!=(const range_iterator it) const noexcept {
        return this->node_ != it.node_;
    }

    void swap(range_iterator &other) noexcept {
        using std::swap;
        swap(this->node_, other.node_);
    }

private:
    friend range<T>;

    range_iterator(node * other)
        : node_(other)
    {
    }

    node * node_;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_TEMPLATECLASS range_const_iterator
{
public:
    using node                      = range_node<T>;
    using iterator_category         = std::forward_iterator_tag;
    using value_type                = T;
    using difference_type           = std::ptrdiff_t;
    using pointer                   = const value_type *;
    using reference                 = const value_type &;

    range_const_iterator() noexcept
        : node_(nullptr)
    {
    }

    range_const_iterator(range_const_iterator &&other) noexcept
        : node_(other.node_)
    {
        other.node_ = nullptr;
    }

    range_const_iterator(const range_const_iterator &other) noexcept
        : node_(nullptr)
    {
        if(other.node_ != nullptr)
            this->node_ = copy_iterator<T>(*other.node_);
    }

    ~range_const_iterator()
    {
    }

    reference operator*() const noexcept {
        return this->node_->value_;
    }

    range_const_iterator<T> &operator++() noexcept {
        this->node_ = this->node_->next_;
        return *this;
    }

    range_const_iterator<T> operator++(int) noexcept {
        range_iterator<T> it(this->node_);
        ++it;
        return it;
    }

    pointer operator->() noexcept {
        return &this->node_->value_;
    }

    bool operator==(const range_const_iterator &it) const noexcept {
        return this->node_ == it.node_;
    }

    bool operator!=(const range_const_iterator &it) const noexcept {
        return this->node_ != it.node_;
    }

    void swap(range_const_iterator &other) noexcept {
        using std::swap;
        swap(this->node_, other.node_);
    }

private:
    friend range<T>;

    range_const_iterator(node * other)
        : node_(other)
    {
    }

    node * node_;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_TEMPLATECLASS range
{
public:
    using node              = range_node<T>;
    using iterator          = range_iterator<T>;
    using const_iterator    = range_const_iterator<T>;

    range() noexcept
        : node_(nullptr)
    {
    }

    range(range &&other) noexcept
        : node_(other.node_),
          static_data_(std::move(other.static_data_))
    {
        other.node_ = nullptr;
    }

    range(const range &other) noexcept
        : node_(nullptr)
    {
        node * other_node = other.node_;
        node ** root = &this->node_;

        while(other_node != nullptr) {
            node * n = this->construct_node(T(other_node->value_));
            if(n == nullptr)
                return;

            *root = n;
            root = &(*root)->next_;

            other_node = other_node->next_;
        }
    }

    range &operator=(range &&other) noexcept {
        this->clear();
        this->node_ = other.node_;
        this->static_data_ = std::move(other.static_data_);

        if(this->node_ == &*other.static_data_)
            this->node_ = &*this->static_data_;

        other.node_ = nullptr;
        return *this;
    }

    range &operator=(const range &other) noexcept {
        range<T> tmp(other);
        *this = std::move(tmp);
        return *this;
    }

    ~range() {
        this->clear();
    }

    iterator begin() noexcept {
        return deep::core::result::range<T>::iterator(this->node_);
    }

    iterator end() noexcept {
        return deep::core::result::range<T>::iterator(nullptr);
    }

    const_iterator begin() const noexcept {
        return deep::core::result::range<T>::const_iterator(this->node_);
    }

    const_iterator end() const noexcept {
        return deep::core::result::range<T>::const_iterator(nullptr);
    }

    const_iterator cbegin() const noexcept {
        return deep::core::result::range<T>::const_iterator(this->node_);
    }

    const_iterator cend() const noexcept {
        return deep::core::result::range<T>::const_iterator(nullptr);
    }

    void append(T &&value) noexcept {
        node * n = construct_node(std::move(value));
        if(n == nullptr)
            return;

        n->next_ = this->node_;
        this->node_ = n;
    }

    std::size_t size() const noexcept {
        std::size_t size = 0;
        node * n = this->node_;

        while(n != nullptr) {
            size++;
            n = n->next_;
        }

        return size;
    }

    bool is_empty() const noexcept {
        return this->node_ == nullptr;
    }

    void append(const T &argument) noexcept {
        T tmp(argument);
        this->append(std::move(tmp));
    }

    void clear() noexcept {
        node * n = this->node_;

        if(n != nullptr && n == &*this->static_data_)
            n = n->next_;

        while(n != nullptr) {
            node * next = n->next_;
            delete n;
            n = next;
        }

        this->node_ = nullptr;
    }

    void swap(range<T> &other) {
        using std::swap;
        swap(this->node_, other.node_);
    }

private:
    range(node * node)
        : node_(node)
    {
    }

    node * construct_node(T &&value) noexcept {
        node * n = new (std::nothrow) node(std::move(value));
        if(n == nullptr) {
            if(!this->static_data_.has_value()) {
                this->static_data_ = node(std::move(value));
                n = &*this->static_data_;
            } else {
                return nullptr;
            }
        }

        return n;
    }

    node * node_;
    deep::core::optional<node> static_data_;
};

} /* result */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_RESULT_RANGE_HPP_INCLUDED */
