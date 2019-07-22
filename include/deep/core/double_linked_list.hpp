#ifndef DEEP_CORE_DOUBLELINKEDLIST_HPP_INCLUDED
#define DEEP_CORE_DOUBLELINKEDLIST_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <utility>
#include <iterator>
#include <memory>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

template <typename T> struct double_linked_list_node;

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE double_linked_list_node_base
{
    double_linked_list_node_base *next_;
    double_linked_list_node_base *previous_;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr double_linked_list_node_base() noexcept
        : next_(this),
          previous_(this)
    {
    }

    double_linked_list_node_base(double_linked_list_node_base &&) = delete;
    double_linked_list_node_base(const double_linked_list_node_base &) = delete;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~double_linked_list_node_base() = default;

    //DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_node_base *as_base() noexcept {
    //    return this;
    //}
    //
    //DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const double_linked_list_node_base *as_base() const noexcept {
    //    return this;
    //}

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_node<T> *as_node() noexcept {
        return static_cast<double_linked_list_node<T> *>(this);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const double_linked_list_node<T> *as_node() const noexcept {
        return static_cast<const double_linked_list_node<T> *>(this);
    }

    double_linked_list_node_base &operator=(double_linked_list_node_base &&) = delete;
    double_linked_list_node_base &operator=(const double_linked_list_node_base &) = delete;
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE double_linked_list_node : deep::core::detail::double_linked_list_node_base<T>
{
    T value_;

    template <typename... Args, typename = std::enable_if_t<std::is_constructible<T, Args &&...>::value>>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    explicit double_linked_list_node(Args&&... a) noexcept(noexcept(std::is_nothrow_constructible<T, Args &&...>::value))
        : value_(std::forward<Args>(a)...)
    {
    }
};

} /* detail */

template <typename T> class basic_double_linked_list;
template <typename T> class double_linked_list_const_iterator;

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE double_linked_list_iterator
{
public:
    using difference_type   = std::ptrdiff_t;
    using value_type        = T;
    using pointer           = value_type *;
    using reference         = value_type &;
    using iterator_category = std::bidirectional_iterator_tag;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_iterator() noexcept
        : node_(nullptr)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_iterator(double_linked_list_iterator &&) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_iterator(const double_linked_list_iterator &) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~double_linked_list_iterator() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS reference operator*() const {
        return this->node_->as_node()->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS pointer operator->() const {
        return std::addressof(this->node_->as_node()->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_iterator &operator++() {
        this->node_ = this->node_->next_;
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_iterator &operator--() {
        this->node_ = this->node_->previous_;
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_iterator operator++(int) {
        double_linked_list_iterator it(*this);
        ++(*this);
        return it;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_iterator operator--(int) {
        double_linked_list_iterator it(*this);
        --(*this);
        return it;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_iterator &operator=(double_linked_list_iterator &&) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_iterator &operator=(const double_linked_list_iterator &) noexcept = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool operator==(const double_linked_list_iterator &other) const noexcept {
        return this->node_ == other.node_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool operator!=(const double_linked_list_iterator &other) const noexcept {
        return !(*this == other);
    }

private:
    friend deep::core::basic_double_linked_list<T>;
    friend deep::core::double_linked_list_const_iterator<T>;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS explicit double_linked_list_iterator(deep::core::detail::double_linked_list_node_base<T> *p)
        : node_(p)
    {
    }

    deep::core::detail::double_linked_list_node_base<T> *node_;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE double_linked_list_const_iterator
{
public:
    using difference_type   = std::ptrdiff_t;
    using value_type        = T;
    using pointer           = const value_type *;
    using reference         = const value_type &;
    using iterator_category = std::bidirectional_iterator_tag;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator() noexcept
        : node_(nullptr)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator(const double_linked_list_iterator<T> &other) noexcept
        : node_(other.node_)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator(double_linked_list_const_iterator &&) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator(const double_linked_list_const_iterator &) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~double_linked_list_const_iterator() = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS reference operator*() const {
        return this->node_->as_node()->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS pointer operator->() const {
        return std::addressof(this->node_->as_node()->value_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator &operator++() {
        this->node_ = this->node_->next_;
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator &operator--() {
        this->node_ = this->node_->previous_;
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator operator++(int) {
        double_linked_list_const_iterator it(*this);
        ++(*this);
        return it;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator operator--(int) {
        double_linked_list_const_iterator it(*this);
        --(*this);
        return it;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator &operator=(double_linked_list_const_iterator &&) noexcept = default;
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS double_linked_list_const_iterator &operator=(const double_linked_list_const_iterator &) noexcept = default;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool operator==(const double_linked_list_const_iterator &other) const noexcept {
        return this->node_ == other.node_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool operator!=(const double_linked_list_const_iterator &other) const noexcept {
        return !(*this == other);
    }

private:
    friend deep::core::basic_double_linked_list<T>;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS explicit double_linked_list_const_iterator(deep::core::detail::double_linked_list_node_base<T> *p)
        : node_(p)
    {
    }

    deep::core::detail::double_linked_list_node_base<T> *node_;
};

/*
* A classe basic_double_linked_list existe para que seja possível criar classes
* (não template) derivadas da lista sem que seja necessário utilizar uma VTable
* e com alguma garantia de que o programador não consiga destruir uma instancia da
* classe derivada pelo ponteiro de uma classe base (por causa do destrutor protected).
*/
template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE basic_double_linked_list
{
    using node_type = deep::core::detail::double_linked_list_node<T>;
    using node_base_type = deep::core::detail::double_linked_list_node_base<T>;

public:
    using value_type             = T;
    using size_type              = std::size_t;
    using difference_type        = std::ptrdiff_t;
    using reference              = value_type &;
    using const_reference        = const value_type &;
    using pointer                = value_type *;
    using const_pointer          = const value_type *;
    using iterator               = deep::core::double_linked_list_iterator<T>;
    using const_iterator         = deep::core::double_linked_list_const_iterator<T>;
    using reverse_iterator       = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS constexpr basic_double_linked_list() noexcept
        : size_(0)
    {
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS basic_double_linked_list(basic_double_linked_list &&other) noexcept
        : basic_double_linked_list()
    {
        this->swap(other);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS basic_double_linked_list(const basic_double_linked_list &other)
        : basic_double_linked_list()
    {
        for(auto &v : other)
            this->push_back(v);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void swap(basic_double_linked_list &other) noexcept {
        using std::swap;

        if(!this->empty() && !other.empty()) {
            auto this_first = this->end_.next_;
            auto this_last = this->end_.previous_;

            auto other_first = other.end_.next_;
            auto other_last = other.end_.previous_;

            this->unlink_nodes(this_first, this_last);
            other.unlink_nodes(other_first, other_last);

            this->link_nodes(this->get_end_as_node(), other_first, other_last);
            other.link_nodes(other.get_end_as_node(), this_first, this_last);
        } else if(!this->empty()) {
            auto this_first = this->end_.next_;
            auto this_last = this->end_.previous_;

            this->unlink_nodes(this_first, this_last);

            other.link_nodes(other.get_end_as_node(), this_first, this_last);
        } else if(!other.empty()) {
            auto other_first = other.end_.next_;
            auto other_last = other.end_.previous_;

            other.unlink_nodes(other_first, other_last);

            this->link_nodes(this->get_end_as_node(), other_first, other_last);
        }

        swap(this->size_, other.size_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS iterator begin() noexcept {
        return iterator(this->end_.next_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_iterator begin() const noexcept {
        return this->cbegin();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_iterator cbegin() const noexcept {
        return const_iterator(this->end_.next_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS iterator end() noexcept {
        return iterator(this->get_end_as_node());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_iterator end() const noexcept {
        return this->cend();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_iterator cend() const noexcept {
        return const_iterator(this->get_end_as_node());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS reverse_iterator rbegin() noexcept {
        return reverse_iterator(this->end());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_reverse_iterator rbegin() const noexcept {
        return this->crbegin();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_reverse_iterator crbegin() const noexcept {
        return const_reverse_iterator(this->end());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS reverse_iterator rend() noexcept {
        return reverse_iterator(this->begin());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_reverse_iterator rend() const noexcept {
        return this->crbegin();
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_reverse_iterator crend() const noexcept {
        return const_reverse_iterator(this->cbegin());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS reference front() {
        return this->end_.next_->as_node()->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_reference front() const {
        return this->end_.next_->as_node()->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS reference back() {
        return this->end_.previous_->as_node()->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS const_reference back() const {
        return this->end_.previous_->as_node()->value_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS bool empty() const noexcept {
        return this->size_ == 0;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS size_type size() const noexcept {
        return this->size_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void clear() {
        while(!this->empty())
            this->erase(this->begin());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS iterator insert(const_iterator pos, T &&value) {
        node_type * new_node = new (std::nothrow) node_type(std::move(value));

        if(new_node == nullptr)
            deep::core::show_message_and_exit("Não foi possível alocar um node no método insert(const_iterator, T&&) para a basic_double_linked_list", 1);

        this->link_nodes(pos.node_, new_node, new_node);
        this->size_++;

        return iterator(new_node);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS iterator insert(const_iterator pos, const T &value) {
        node_type * new_node = new (std::nothrow) node_type(value);

        if(new_node == nullptr)
            deep::core::show_message_and_exit("Não foi possível alocar um node no método insert(const_iterator, T) para a basic_double_linked_list", 1);

        this->link_nodes(pos.node_, new_node, new_node);
        this->size_++;

        return iterator(new_node);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<std::is_constructible<T, Args&&...>::value, iterator> emplace(const_iterator pos, Args&&... a) {
        node_type * new_node = new (std::nothrow) node_type(std::forward<Args>(a)...);

        if(new_node == nullptr)
            deep::core::show_message_and_exit("Não foi possível alocar um node no método emplace(const_iterator, Args&&...) para a basic_double_linked_list", 1);

        this->link_nodes(pos.node_, new_node, new_node);
        this->size_++;

        return iterator(new_node);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS iterator erase(const_iterator pos) {
        node_base_type *n = pos.node_;
        node_base_type *next = n->next_;

        this->unlink_nodes(n, n);
        this->size_--;

        delete n->as_node();

        return iterator(next);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void push_front(T &&value) {
        this->insert(this->begin(), std::move(value));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void push_front(const T &value) {
        this->insert(this->begin(), value);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<std::is_constructible<T, Args&&...>::value, reference> emplace_front(Args&&... a) {
        return *this->emplace(this->begin(), std::forward<Args>(a)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void pop_front() {
        this->erase(this->begin());
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void push_back(T &&value) {
        this->insert(this->end(), std::move(value));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void push_back(const T &value) {
        this->insert(this->end(), value);
    }

    template <typename... Args>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE std::enable_if_t<std::is_constructible<T, Args&&...>::value, reference> emplace_back(Args&&... a) {
        return *this->emplace(this->end(), std::forward<Args>(a)...);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void pop_back() {
        this->erase(std::prev(this->end()));
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS basic_double_linked_list &operator=(basic_double_linked_list &&other) noexcept {
        basic_double_linked_list tmp(std::move(other));
        this->swap(tmp);
        return *this;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS basic_double_linked_list &operator=(const basic_double_linked_list &other) {
        basic_double_linked_list tmp(other);
        this->swap(tmp);
        return *this;
    }

protected:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS ~basic_double_linked_list() {
        this->clear();
    }

private:
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS node_base_type *get_end_as_node() const noexcept {
        return &const_cast<node_base_type &>(this->end_);
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void unlink_nodes(node_base_type *first, node_base_type *last) {
        first->previous_->next_ = last->next_;
        last->next_->previous_ = first->previous_;
    }

    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS void link_nodes(node_base_type *pos, node_base_type *first, node_base_type *last) {
        pos->previous_->next_ = first;
        first->previous_ = pos->previous_;
        pos->previous_ = last;
        last->next_ = pos;
    }

    size_type size_;
    node_base_type end_;
};

template <typename T>
class DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE double_linked_list : public deep::core::basic_double_linked_list<T>
{
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deepfw */

#endif /* DEEP_CORE_DOUBLELINKEDLIST_HPP_INCLUDED */
