#include "deep/core/result/stack.hpp"
#include "deep/core/static_storage.hpp"
#include "deep/core/show_message_and_exit.hpp"

namespace {

class DEEPBASE_CORE_VISIBILITY_HIDDEN general_category final : public deep::core::result::category
{
public:
    const char *get_name() const noexcept override {
        return "deep-core-general";
    }

    const char *get_message(deep::core::result::severity severity, int) const noexcept override {
        switch(severity) {
        case deep::core::result::severity::error:
            return "Generic error";

        case deep::core::result::severity::warning:
            return "Generic warning";

        case deep::core::result::severity::success:
            return "Success";
        }

        deep::core::show_message_and_exit(("Invalid severity: " + std::to_string(static_cast<int>(severity))).data(), 1);
    }

    static general_category &instance() noexcept {
        static general_category cat;
        return cat;
    }

private:
    general_category() noexcept = default;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN stack_item_node : public deep::core::result::stack::item
{
    explicit stack_item_node() noexcept
        : next_(this),
          previous_(this)
    {
    }

    stack_item_node(stack_item_node &&) = delete;
    stack_item_node(const stack_item_node &) = delete;
    ~stack_item_node() = default;

    bool is_empty() const noexcept {
        return this->next_ == this;
    }

    stack_item_node &operator=(stack_item_node &&) = delete;
    stack_item_node &operator=(const stack_item_node &) = delete;

    stack_item_node *next_;
    stack_item_node *previous_;

    template <typename T>
    static stack_item_node *construct(T &storage) noexcept {
        stack_item_node::validate_storage(storage);
        return new (static_cast<void *>(&storage)) stack_item_node;
    }

    template <typename T>
    static void destruct(T &storage) noexcept {
        stack_item_node::validate_storage(storage);
        stack_item_node::from_storage(storage)->~stack_item_node();
    }

    template <typename T>
    static stack_item_node *from_storage(T &storage) noexcept {
        stack_item_node::validate_storage(storage);
        return reinterpret_cast<stack_item_node *>(&storage);
    }

    template <typename T>
    static const stack_item_node *from_storage(const T &storage) noexcept {
        stack_item_node::validate_storage(storage);
        return reinterpret_cast<const stack_item_node *>(&storage);
    }

    template <typename T>
    static constexpr void validate_storage(const T &) noexcept {
        static_assert(sizeof(stack_item_node) <= sizeof(T) && alignof(stack_item_node) <= alignof(T), "O tipo informado não é suficiente para armazenar um stack_item_node");
    }

    static stack_item_node *from_item(deep::core::result::stack::item *p) noexcept {
        return static_cast<stack_item_node *>(p);
    }

    static const stack_item_node *from_item(const deep::core::result::stack::item *p) noexcept {
        return static_cast<const stack_item_node *>(p);
    }
};

void deep_stack_unlink_nodes(stack_item_node *first, stack_item_node *last)
{
    first->previous_->next_ = last->next_;
    last->next_->previous_ = first->previous_;

    last->next_ = first;
    first->previous_ = last;
}

void deep_stack_link_nodes(stack_item_node *pos, stack_item_node *first, stack_item_node *last)
{
    pos->next_->previous_ = last;
    last->next_ = pos->next_;
    pos->next_ = first;
    first->previous_ = pos;
}


struct DEEPBASE_CORE_VISIBILITY_HIDDEN concrete_stack_item : public stack_item_node
{
    explicit concrete_stack_item(int value, const deep::core::result::category &cat, deep::core::result::severity sev) noexcept
        : value_(value),
          severity_(sev),
          category_(&cat)
    {
    }

    concrete_stack_item(concrete_stack_item &&) = delete;
    concrete_stack_item(const concrete_stack_item &) = delete;
    ~concrete_stack_item() = default;

    concrete_stack_item &operator=(concrete_stack_item &&) = delete;
    concrete_stack_item &operator=(const concrete_stack_item &) = delete;

    int value_;
    deep::core::result::severity severity_;
    const deep::core::result::category *category_;
    deep::core::result::argument_list arguments_;

    static concrete_stack_item *new_item(int value, const deep::core::result::category &cat, deep::core::result::severity sev) noexcept {
        auto ptr = new (std::nothrow) concrete_stack_item(value, cat, sev);

        if(ptr == nullptr) {
            ptr = concrete_stack_item::static_objects_.construct(value, cat, sev);

            if(ptr == nullptr)
                deep::core::show_message_and_exit("Não foi possível obter um espaço estático para a construção de um item (result::stack)", 1);
        }

        return ptr;
    }

    static void delete_item(concrete_stack_item *ptr) noexcept {
        if(concrete_stack_item::static_objects_.contains(ptr))
            concrete_stack_item::static_objects_.destruct(ptr);
        else
            delete ptr;
    }

    static concrete_stack_item *downcast(deep::core::result::stack::item *p) noexcept {
        return static_cast<concrete_stack_item *>(p);
    }

    static const concrete_stack_item *downcast(const deep::core::result::stack::item *p) noexcept {
        return static_cast<const concrete_stack_item *>(p);
    }

    static deep::core::static_storage<concrete_stack_item, 64> static_objects_;
};

}

deep::core::static_storage<concrete_stack_item, 64> concrete_stack_item::static_objects_{};
static concrete_stack_item s_default_success_item(0, general_category::instance(), deep::core::result::severity::success);

deep::core::result::stack::stack() noexcept
{
    stack_item_node::construct(this->impl_);
}

deep::core::result::stack::stack(deep::core::result::stack &&other)
    : stack()
{
    this->swap(other);
}

deep::core::result::stack::stack(const deep::core::result::stack &other)
    : stack()
{
    stack_item_node * const this_root = stack_item_node::from_storage(this->impl_);

    for(auto &item : other) {
        auto *new_item = concrete_stack_item::new_item(item.get_value(), item.get_category(), item.get_severity());

        for(auto &arg : item.get_argument_range())
            new_item->arguments_.set_argument(arg.get_name(), arg.get_value());

        deep_stack_link_nodes(this_root->previous_, new_item, new_item);
    }
}

deep::core::result::stack::~stack()
{
    this->reset();
    stack_item_node::destruct(this->impl_);
}

deep::core::result::stack::iterator deep::core::result::stack::begin() noexcept
{
    stack_item_node * const root = stack_item_node::from_storage(this->impl_);

    if(root->is_empty())
        return {};

    return deep::core::result::stack::iterator(root->next_);
}

deep::core::result::stack::const_iterator deep::core::result::stack::begin() const noexcept
{
    return this->cbegin();
}

deep::core::result::stack::const_iterator deep::core::result::stack::cbegin() const noexcept
{
    const stack_item_node * const root = stack_item_node::from_storage(this->impl_);

    if(root->is_empty())
        return {};

    return deep::core::result::stack::const_iterator(root->next_);
}

deep::core::result::stack::iterator deep::core::result::stack::end() noexcept
{
    stack_item_node * const root = stack_item_node::from_storage(this->impl_);

    if(root->is_empty())
        return {};

    return deep::core::result::stack::iterator(root);
}

deep::core::result::stack::const_iterator deep::core::result::stack::end() const noexcept
{
    return this->cend();
}

deep::core::result::stack::const_iterator deep::core::result::stack::cend() const noexcept
{
    const stack_item_node * const root = stack_item_node::from_storage(this->impl_);

    if(root->is_empty())
        return {};

    return deep::core::result::stack::const_iterator(root);
}

void deep::core::result::stack::reset() noexcept
{
    stack_item_node *root = stack_item_node::from_storage(this->impl_);

    while(!root->is_empty()) {
        concrete_stack_item *item = concrete_stack_item::downcast(root->next_);

        deep_stack_unlink_nodes(item, item);

        concrete_stack_item::delete_item(item);
    }
}

void deep::core::result::stack::swap(deep::core::result::stack &other) noexcept
{
    stack_item_node *this_root = stack_item_node::from_storage(this->impl_);
    stack_item_node *other_root = stack_item_node::from_storage(other.impl_);

    if(!this_root->is_empty() && !other_root->is_empty()) {
        auto this_first = this_root->next_;
        auto this_last = this_root->previous_;

        auto other_first = other_root->next_;
        auto other_last = other_root->previous_;

        deep_stack_unlink_nodes(this_first, this_last);
        deep_stack_unlink_nodes(other_first, other_last);

        deep_stack_link_nodes(this_root, other_first, other_last);
        deep_stack_link_nodes(other_root, this_first, this_last);
    } else if(!this_root->is_empty()) {
        auto this_first = this_root->next_;
        auto this_last = this_root->previous_;

        deep_stack_unlink_nodes(this_first, this_last);

        deep_stack_link_nodes(other_root, this_first, this_last);
    } else if(!other_root->is_empty()) {
        auto other_first = other_root->next_;
        auto other_last = other_root->previous_;

        deep_stack_unlink_nodes(other_first, other_last);

        deep_stack_link_nodes(this_root, other_first, other_last);
    }
}

int deep::core::result::stack::get_value() const noexcept
{
    auto it = this->begin();

    if(it != this->end())
        return it->get_value();

    return s_default_success_item.get_value();
}

bool deep::core::result::stack::has_failed() const noexcept
{
    auto it = this->begin();

    if(it != this->end())
        return it->has_failed();

    return s_default_success_item.has_failed();
}

bool deep::core::result::stack::has_succedded() const noexcept
{
    auto it = this->begin();

    if(it != this->end())
        return it->has_succedded();

    return s_default_success_item.has_succedded();
}

deep::core::result::severity deep::core::result::stack::get_severity() const noexcept
{
    auto it = this->begin();

    if(it != this->end())
        return it->get_severity();

    return s_default_success_item.get_severity();
}

const char *deep::core::result::stack::get_message() const noexcept
{
    auto it = this->begin();

    if(it != this->end())
        return it->get_message();

    return s_default_success_item.get_message();
}

const deep::core::result::category &deep::core::result::stack::get_category() const noexcept
{
    auto it = this->begin();

    if(it != this->end())
        return it->get_category();

    return s_default_success_item.get_category();
}

deep::core::result::argument_list &deep::core::result::stack::get_argument_range() noexcept
{
    auto it = this->begin();

    if(it != this->end())
        return it->get_argument_range();

    return s_default_success_item.get_argument_range();
}

const deep::core::result::argument_list &deep::core::result::stack::get_argument_range() const noexcept
{
    auto it = this->begin();

    if(it != this->end())
        return it->get_argument_range();

    return s_default_success_item.get_argument_range();
}

deep::core::result::stack &deep::core::result::stack::operator=(deep::core::result::stack &&other) noexcept
{
    deep::core::result::stack tmp(std::move(other));
    this->swap(tmp);
    return *this;
}

deep::core::result::stack &deep::core::result::stack::operator=(const deep::core::result::stack &other)
{
    deep::core::result::stack tmp(other);
    this->swap(tmp);
    return *this;
}

bool deep::core::result::stack::operator==(const deep::core::result::stack &other) const noexcept
{
    const stack_item_node * const this_root = stack_item_node::from_storage(this->impl_);
    const stack_item_node * const other_root = stack_item_node::from_storage(other.impl_);

    if(this_root->is_empty() && other_root->is_empty())
        return true;

    if(!this_root->is_empty() && !other_root->is_empty())
        return *concrete_stack_item::downcast(this_root->next_) == *concrete_stack_item::downcast(other_root->next_);

    return false;
}

bool deep::core::result::stack::operator!=(const deep::core::result::stack &other) const noexcept
{
    return !(*this == other);
}

deep::core::result::stack::item &deep::core::result::stack::push_item(const deep::core::result::category &cat, int value)
{
    auto new_item = concrete_stack_item::new_item(value, cat, deep::core::result::severity::error);

    deep_stack_link_nodes(stack_item_node::from_storage(this->impl_), new_item, new_item);

    return *new_item;
}

/*** item ***/
int deep::core::result::stack::item::get_value() const noexcept
{
    return concrete_stack_item::downcast(this)->value_;
}

bool deep::core::result::stack::item::has_succedded() const noexcept
{
    return !this->has_failed();
}

bool deep::core::result::stack::item::has_failed() const noexcept
{
    return this->get_severity() == deep::core::result::severity::error;
}

const char *deep::core::result::stack::item::get_message() const noexcept
{
    return this->get_category().get_message(this->get_severity(), this->get_value());
}

const deep::core::result::category &deep::core::result::stack::item::get_category() const noexcept
{
    return *concrete_stack_item::downcast(this)->category_;
}

void deep::core::result::stack::item::set_severity(deep::core::result::severity severity) noexcept
{
    concrete_stack_item::downcast(this)->severity_ = severity;
}

deep::core::result::severity deep::core::result::stack::item::get_severity() const noexcept
{
    return concrete_stack_item::downcast(this)->severity_;
}

void deep::core::result::stack::item::set_argument(const std::string &name, const std::string &value)
{
    auto data = concrete_stack_item::downcast(this);

    data->arguments_.set_argument(name, value);
}

const char *deep::core::result::stack::item::get_argument_value(const std::string &name) const
{
    auto data = concrete_stack_item::downcast(this);

    for(auto &arg : data->arguments_) {
        if(arg.get_name() == name)
            return arg.get_value();
    }

    return "";
}

deep::core::result::argument_list &deep::core::result::stack::item::get_argument_range() noexcept
{
    return concrete_stack_item::downcast(this)->arguments_;
}

const deep::core::result::argument_list &deep::core::result::stack::item::get_argument_range() const noexcept
{
    return concrete_stack_item::downcast(this)->arguments_;
}

bool deep::core::result::stack::item::operator==(const deep::core::result::stack::item &other) const noexcept
{
    auto &this_data = *concrete_stack_item::downcast(this);
    auto &other_data = *concrete_stack_item::downcast(&other);

    return this_data.value_ == other_data.value_ && *this_data.category_ == *other_data.category_;
}

bool deep::core::result::stack::item::operator!=(const deep::core::result::stack::item &other) const noexcept
{
    return !(*this == other);
}

deep::core::result::stack::item::item()
{
}

deep::core::result::stack::item::~item()
{
}

/*** iterator ***/
deep::core::result::stack::iterator::iterator() noexcept
    : item_(nullptr)
{
}

deep::core::result::stack::iterator::iterator(deep::core::result::stack::iterator &&other) noexcept
    : iterator()
{
    this->swap(other);
}

deep::core::result::stack::iterator::iterator(const deep::core::result::stack::iterator &other) noexcept
    : item_(other.item_)
{
}

deep::core::result::stack::iterator::~iterator()
{
}

void deep::core::result::stack::iterator::swap(deep::core::result::stack::iterator &other) noexcept
{
    using std::swap;
    swap(this->item_, other.item_);
}

deep::core::result::stack::iterator::reference deep::core::result::stack::iterator::operator*() const
{
    return *this->item_;
}

deep::core::result::stack::iterator::pointer deep::core::result::stack::iterator::operator->() const
{
    return this->item_;
}

deep::core::result::stack::iterator &deep::core::result::stack::iterator::operator++()
{
    this->item_ = stack_item_node::from_item(this->item_)->next_;
    return *this;
}

deep::core::result::stack::iterator deep::core::result::stack::iterator::operator++(int)
{
    deep::core::result::stack::iterator it(*this);

    ++(*this);

    return it;
}

deep::core::result::stack::iterator &deep::core::result::stack::iterator::operator=(deep::core::result::stack::iterator &&other) noexcept
{
    deep::core::result::stack::iterator tmp(std::move(other));
    this->swap(tmp);
    return *this;
}

deep::core::result::stack::iterator &deep::core::result::stack::iterator::operator=(const deep::core::result::stack::iterator &other) noexcept
{
    deep::core::result::stack::iterator tmp(other);
    this->swap(tmp);
    return *this;
}

bool deep::core::result::stack::iterator::operator==(const deep::core::result::stack::iterator &other) const noexcept
{
    return this->item_ == other.item_;
}

bool deep::core::result::stack::iterator::operator!=(const deep::core::result::stack::iterator &other) const noexcept
{
    return !(*this == other);
}

deep::core::result::stack::iterator::iterator(deep::core::result::stack::item *p) noexcept
    : item_(p)
{
}

/*** const_iterator ***/
deep::core::result::stack::const_iterator::const_iterator() noexcept
    : item_(nullptr)
{
}

deep::core::result::stack::const_iterator::const_iterator(const iterator &other) noexcept
    : item_(other.operator->())
{
}

deep::core::result::stack::const_iterator::const_iterator(deep::core::result::stack::const_iterator &&other) noexcept
    : const_iterator()
{
    this->swap(other);
}

deep::core::result::stack::const_iterator::const_iterator(const deep::core::result::stack::const_iterator &other) noexcept
    : item_(other.item_)
{
}

deep::core::result::stack::const_iterator::~const_iterator()
{
}

void deep::core::result::stack::const_iterator::swap(deep::core::result::stack::const_iterator &other) noexcept
{
    using std::swap;
    swap(this->item_, other.item_);
}

deep::core::result::stack::const_iterator::reference deep::core::result::stack::const_iterator::operator*() const
{
    return *this->item_;
}

deep::core::result::stack::const_iterator::pointer deep::core::result::stack::const_iterator::operator->() const
{
    return this->item_;
}

deep::core::result::stack::const_iterator &deep::core::result::stack::const_iterator::operator++()
{
    this->item_ = stack_item_node::from_item(this->item_)->next_;
    return *this;
}

deep::core::result::stack::const_iterator deep::core::result::stack::const_iterator::operator++(int)
{
    deep::core::result::stack::const_iterator it(*this);

    ++(*this);

    return it;
}

deep::core::result::stack::const_iterator &deep::core::result::stack::const_iterator::operator=(const iterator &other) noexcept
{
    deep::core::result::stack::const_iterator tmp(other);
    this->swap(tmp);
    return *this;
}

deep::core::result::stack::const_iterator &deep::core::result::stack::const_iterator::operator=(deep::core::result::stack::const_iterator &&other) noexcept
{
    deep::core::result::stack::const_iterator tmp(std::move(other));
    this->swap(tmp);
    return *this;
}

deep::core::result::stack::const_iterator &deep::core::result::stack::const_iterator::operator=(const deep::core::result::stack::const_iterator &other) noexcept
{
    deep::core::result::stack::const_iterator tmp(other);
    this->swap(tmp);
    return *this;
}

bool deep::core::result::stack::const_iterator::operator==(const deep::core::result::stack::const_iterator &other) const noexcept
{
    return this->item_ == other.item_;
}

bool deep::core::result::stack::const_iterator::operator!=(const deep::core::result::stack::const_iterator &other) const noexcept
{
    return !(*this == other);
}

deep::core::result::stack::const_iterator::const_iterator(const deep::core::result::stack::item *p) noexcept
    : item_(p)
{
}
